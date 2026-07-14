/*
 * goHard.hpp
 *
 *  Created on: Apr 26, 2026
 *      Author: skipper
 */

#ifndef INC_GOHARD_HPP_
#define INC_GOHARD_HPP_

#include <ssd1306.hpp>
#include "stdint.h"

class goHard_OLED {

public:
  // Constructor
  goHard_OLED() {

  }

};

/** @brief typedef struct to represent RGB LED
 */
typedef struct {
  /// @brief brightness of RED
  uint8_t r;
  /// @brief brightness of GRN
  uint8_t g;
  /// @brief brightness of BLU
  uint8_t b;
} goHardRbgLED_t;


/** @brief Class to handle GoHard mouse's IO
 *
 * */
class goHardIO {
private:

  /* Trackball pearl vars */
  bool ballEventFlag;
  bool ballPressed;
  int8_t ballX;
  int8_t ballY;
  uint8_t ballStepCnt;

};

#endif /* INC_GOHARD_HPP_ */
