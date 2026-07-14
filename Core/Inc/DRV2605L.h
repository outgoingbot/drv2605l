#ifndef DRV2605L_H_
#define DRV2605L_H_

#include "stm32f4xx_hal.h"
#include <cstddef>
#include <cstdint>

/** Blocking STM32 HAL driver for the TI DRV2605L haptic driver. */
class DRV2605L {
public:
    static constexpr uint8_t DefaultAddress = 0x5A; // 7-bit I2C address
    static constexpr uint8_t SequenceLength = 8;

    enum class Actuator : uint8_t { ERM = 0, LRA = 1 };
    enum class Mode : uint8_t {
        InternalTrigger = 0,
        ExternalEdge = 1,
        ExternalLevel = 2,
        PwmOrAnalog = 3,
        AudioToVibe = 4,
        RealTimePlayback = 5,
        Diagnostics = 6,
        AutoCalibration = 7
    };
    enum class Library : uint8_t {
        Empty = 0, ErmA = 1, ErmB = 2, ErmC = 3, ErmD = 4,
        ErmE = 5, Lra = 6, ErmF = 7
    };
    enum class Effect : uint8_t {
        StrongClick100 = 1,
        StrongClick60 = 2,
        SharpClick100 = 4,
        SharpClick60 = 5,
        DoubleClick100 = 10,
        TripleClick100 = 12,
        StrongBuzz100 = 14,
        StrongClick1_100 = 17,
        MediumClick1_100 = 21,
        SharpTick1_100 = 24,
        ShortDoubleClickStrong100 = 27,
        ShortDoubleSharpTick100 = 34,
        LongDoubleSharpClickStrong100 = 37,
        Buzz1_100 = 47,
        PulsingStrong1_100 = 52,
        PulsingSharp1_100 = 56,
        TransitionClick1_100 = 58,
        LongBuzzUntilStopped = 117,
        SmoothHum50 = 118
    };

    /**
     * @param i2c initialized HAL I2C peripheral (for example &hi2c1)
     * @param actuator attached actuator type
     * @param library ROM library appropriate for that actuator
     * @param address7Bit datasheet-format address, normally 0x5A
     * @param timeoutMs timeout for each blocking HAL transaction
     */
    DRV2605L(I2C_HandleTypeDef *i2c, Actuator actuator,
             Library library = Library::ErmA,
             uint8_t address7Bit = DefaultAddress, uint32_t timeoutMs = 100);

    /** Verifies the device and configures internal-trigger ROM playback. */
    HAL_StatusTypeDef begin();
    bool isConnected(uint32_t trials = 3) const;

    HAL_StatusTypeDef setActuator(Actuator actuator);
    HAL_StatusTypeDef setMode(Mode mode);
    HAL_StatusTypeDef selectLibrary(Library library);

    /** slot is 0..7; effectId is 1..123, or 0 to end the sequence. */
    HAL_StatusTypeDef setWaveform(uint8_t slot, uint8_t effectId);
    /** Programs a sequencer delay of units10ms * 10 ms (1..127). */
    HAL_StatusTypeDef setWait(uint8_t slot, uint8_t units10ms);
    HAL_StatusTypeDef clearWaveforms();
    HAL_StatusTypeDef loadSequence(const uint8_t *entries, size_t count);

    HAL_StatusTypeDef play();
    HAL_StatusTypeDef stop();
    HAL_StatusTypeDef isPlaying(bool &playing) const;
    /** Clears the queue, loads one effect, terminates it, and starts playback. */
    HAL_StatusTypeDef playEffect(uint8_t effectId);
    HAL_StatusTypeDef playEffect(Effect effect) {
        return playEffect(static_cast<uint8_t>(effect));
    }

    /** STARTUP_BOOST is enabled by reset; this permits direct A/B testing. */
    HAL_StatusTypeDef setStartupBoost(bool enabled);
    /** ERM BEMF sample period is value * 0.2 ms + 1 ms (0..31). */
    HAL_StatusTypeDef setDriveTime(uint8_t value);

    HAL_StatusTypeDef setRealtimeValue(uint8_t value);
    HAL_StatusTypeDef readStatus(uint8_t &status) const;
    HAL_StatusTypeDef readRegister(uint8_t reg, uint8_t &value) const;
    HAL_StatusTypeDef writeRegister(uint8_t reg, uint8_t value);
    HAL_StatusTypeDef updateRegister(uint8_t reg, uint8_t mask, uint8_t value);

    Actuator actuator() const { return actuator_; }
    Library library() const { return library_; }

private:
    enum Register : uint8_t {
        Status = 0x00, ModeReg = 0x01, Realtime = 0x02, LibraryReg = 0x03,
        WaveSeq1 = 0x04, Go = 0x0C, Feedback = 0x1A,
        Control1 = 0x1B, Control3 = 0x1D
    };

    static bool libraryMatches(Actuator actuator, Library library);

    I2C_HandleTypeDef *i2c_;
    Actuator actuator_;
    Library library_;
    uint16_t address_; // HAL expects the 7-bit address shifted left once
    uint32_t timeoutMs_;
};

#endif // DRV2605L_H_
