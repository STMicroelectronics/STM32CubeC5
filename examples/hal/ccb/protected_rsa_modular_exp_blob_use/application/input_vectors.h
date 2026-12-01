/**
  ******************************************************************************
  * file           : input_vectors.h
  * brief          : Input and reference vectors for RSA blob use example.
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#ifndef INPUT_VECTORS_H
#define INPUT_VECTORS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t RSA4096_exp_P[512];
extern uint8_t RSA4096_exp_Base[512];
extern uint8_t RSA4096_phi_P[512];
extern uint8_t RSA4096_mod[512];
extern uint8_t check_data_out_4096[512];

extern const uint32_t RSA4096_exp_length;
extern const uint32_t RSA4096_mod_length;

#ifdef __cplusplus
}
#endif

#endif /* INPUT_VECTORS_H */
