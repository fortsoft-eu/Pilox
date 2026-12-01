/**
 * Modifications for Pilox.
 * Original source: Simple Window Switcher (see README.md).
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2 of the GNU General Public License
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. See license.txt.
 **
 * Last modified for version 1.0.0.0
 */

#ifndef _H_SWS_VECTOR_H_
#define _H_SWS_VECTOR_H_
#include <stdio.h>
#include <stdint.h>
#include "def.h"
#include "error.h"

typedef struct _sws_vector {
    void* pList;
    int cbSize;
    int cbCapacity;
    int cbElementSize;
} sws_vector;

sws_error_t sws_vector_PushBack(sws_vector* _this, void* pElement);
void sws_vector_Clear(sws_vector* _this);
sws_error_t sws_vector_Initialize(sws_vector* _this, unsigned int cbElementSize);
#endif
