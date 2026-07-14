#include <DRV2605L.h>

namespace {
constexpr uint8_t kDeviceIdMask = 0xE0;
constexpr uint8_t kDrv2605DeviceId = 0xE0;
constexpr uint8_t kStandbyMask = 0x40;
constexpr uint8_t kModeMask = 0x07;
constexpr uint8_t kActuatorMask = 0x80;
constexpr uint8_t kErmOpenLoopMask = 0x20;
constexpr uint8_t kStartupBoostMask = 0x80;
constexpr uint8_t kDriveTimeMask = 0x1F;
constexpr uint8_t kLibraryMask = 0x07;
constexpr uint8_t kGoMask = 0x01;
constexpr uint8_t kMaxEffectId = 123;
}

DRV2605L::DRV2605L(I2C_HandleTypeDef *i2c, Actuator actuator,
                   Library library, uint8_t address7Bit, uint32_t timeoutMs)
    : i2c_(i2c), actuator_(actuator), library_(library),
      address_(static_cast<uint16_t>(address7Bit) << 1), timeoutMs_(timeoutMs) {}

bool DRV2605L::isConnected(uint32_t trials) const {
    return i2c_ != nullptr &&
           HAL_I2C_IsDeviceReady(i2c_, address_, trials, timeoutMs_) == HAL_OK;
}

HAL_StatusTypeDef DRV2605L::begin() {
    if (!isConnected()) return HAL_ERROR;

    uint8_t status = 0;
    HAL_StatusTypeDef result = readStatus(status);
    if (result != HAL_OK) return result;
    if ((status & kDeviceIdMask) != kDrv2605DeviceId) return HAL_ERROR;
    if (!libraryMatches(actuator_, library_)) return HAL_ERROR;

    // Exit standby and select the GO-bit/internal-trigger interface.
    result = updateRegister(ModeReg, kStandbyMask | kModeMask,
                            static_cast<uint8_t>(Mode::InternalTrigger));
    if (result != HAL_OK) return result;
    HAL_Delay(1); // datasheet wake-up time is at most 1 ms

    result = setActuator(actuator_);
    if (result != HAL_OK) return result;
    result = setStartupBoost(true);
    if (result != HAL_OK) return result;
    result = selectLibrary(library_);
    if (result != HAL_OK) return result;
    result = writeRegister(Realtime, 0);
    if (result != HAL_OK) return result;
    return clearWaveforms();
}

HAL_StatusTypeDef DRV2605L::setActuator(Actuator actuator) {
    HAL_StatusTypeDef result = updateRegister(
        Feedback, kActuatorMask,
        actuator == Actuator::LRA ? kActuatorMask : 0);
    if (result != HAL_OK) return result;

    // The embedded ERM ROM libraries are characterized for open-loop operation.
    result = updateRegister(Control3, kErmOpenLoopMask,
                            actuator == Actuator::ERM ? kErmOpenLoopMask : 0);
    if (result == HAL_OK) actuator_ = actuator;
    return result;
}

HAL_StatusTypeDef DRV2605L::setMode(Mode mode) {
    return updateRegister(ModeReg, kStandbyMask | kModeMask,
                          static_cast<uint8_t>(mode));
}

bool DRV2605L::libraryMatches(Actuator actuator, Library library) {
    const bool lraLibrary = library == Library::Lra;
    const bool ermLibrary = library == Library::ErmA || library == Library::ErmB ||
                            library == Library::ErmC || library == Library::ErmD ||
                            library == Library::ErmE || library == Library::ErmF;
    return (actuator == Actuator::LRA) ? lraLibrary : ermLibrary;
}

HAL_StatusTypeDef DRV2605L::selectLibrary(Library library) {
    if (!libraryMatches(actuator_, library)) return HAL_ERROR;
    HAL_StatusTypeDef result = updateRegister(
        LibraryReg, kLibraryMask, static_cast<uint8_t>(library));
    if (result == HAL_OK) library_ = library;
    return result;
}

HAL_StatusTypeDef DRV2605L::setWaveform(uint8_t slot, uint8_t effectId) {
    if (slot >= SequenceLength || effectId > kMaxEffectId) return HAL_ERROR;
    return writeRegister(static_cast<uint8_t>(WaveSeq1 + slot), effectId);
}

HAL_StatusTypeDef DRV2605L::setWait(uint8_t slot, uint8_t units10ms) {
    if (slot >= SequenceLength || units10ms == 0 || units10ms > 127) return HAL_ERROR;
    return writeRegister(static_cast<uint8_t>(WaveSeq1 + slot),
                         static_cast<uint8_t>(0x80 | units10ms));
}

HAL_StatusTypeDef DRV2605L::clearWaveforms() {
    uint8_t empty[SequenceLength] = {};
    if (i2c_ == nullptr) return HAL_ERROR;
    return HAL_I2C_Mem_Write(i2c_, address_, WaveSeq1, I2C_MEMADD_SIZE_8BIT,
                             empty, sizeof(empty), timeoutMs_);
}

HAL_StatusTypeDef DRV2605L::loadSequence(const uint8_t *entries, size_t count) {
    if ((entries == nullptr && count != 0) || count > SequenceLength) return HAL_ERROR;
    HAL_StatusTypeDef result = clearWaveforms();
    if (result != HAL_OK || count == 0) return result;
    for (size_t i = 0; i < count; ++i) {
        const uint8_t value = entries[i];
        if ((value & 0x80) == 0 && value > kMaxEffectId) return HAL_ERROR;
        if ((value & 0x80) != 0 && (value & 0x7F) == 0) return HAL_ERROR;
    }
    return HAL_I2C_Mem_Write(i2c_, address_, WaveSeq1, I2C_MEMADD_SIZE_8BIT,
                             const_cast<uint8_t *>(entries), count, timeoutMs_);
}

HAL_StatusTypeDef DRV2605L::play() { return writeRegister(Go, 1); }
HAL_StatusTypeDef DRV2605L::stop() { return writeRegister(Go, 0); }

HAL_StatusTypeDef DRV2605L::isPlaying(bool &playing) const {
    uint8_t value = 0;
    HAL_StatusTypeDef result = readRegister(Go, value);
    if (result == HAL_OK) playing = (value & kGoMask) != 0;
    return result;
}

HAL_StatusTypeDef DRV2605L::playEffect(uint8_t effectId) {
    if (effectId == 0 || effectId > kMaxEffectId) return HAL_ERROR;
    HAL_StatusTypeDef result = clearWaveforms();
    if (result != HAL_OK) return result;
    result = setWaveform(0, effectId);
    if (result != HAL_OK) return result;
    return play();
}

HAL_StatusTypeDef DRV2605L::setStartupBoost(bool enabled) {
    return updateRegister(Control1, kStartupBoostMask,
                          enabled ? kStartupBoostMask : 0);
}

HAL_StatusTypeDef DRV2605L::setDriveTime(uint8_t value) {
    if (value > kDriveTimeMask) return HAL_ERROR;
    return updateRegister(Control1, kDriveTimeMask, value);
}

HAL_StatusTypeDef DRV2605L::setRealtimeValue(uint8_t value) {
    return writeRegister(Realtime, value);
}

HAL_StatusTypeDef DRV2605L::readStatus(uint8_t &status) const {
    return readRegister(Status, status);
}

HAL_StatusTypeDef DRV2605L::readRegister(uint8_t reg, uint8_t &value) const {
    if (i2c_ == nullptr) return HAL_ERROR;
    return HAL_I2C_Mem_Read(i2c_, address_, reg, I2C_MEMADD_SIZE_8BIT,
                            &value, 1, timeoutMs_);
}

HAL_StatusTypeDef DRV2605L::writeRegister(uint8_t reg, uint8_t value) {
    if (i2c_ == nullptr) return HAL_ERROR;
    return HAL_I2C_Mem_Write(i2c_, address_, reg, I2C_MEMADD_SIZE_8BIT,
                             &value, 1, timeoutMs_);
}

HAL_StatusTypeDef DRV2605L::updateRegister(uint8_t reg, uint8_t mask, uint8_t value) {
    uint8_t current = 0;
    HAL_StatusTypeDef result = readRegister(reg, current);
    if (result != HAL_OK) return result;
    current = static_cast<uint8_t>((current & ~mask) | (value & mask));
    return writeRegister(reg, current);
}
