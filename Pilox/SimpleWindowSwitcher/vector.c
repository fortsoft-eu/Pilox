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

#include "vector.h"

sws_error_t sws_vector_PushBack(sws_vector* _this, void* pElement) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (!rv) {
        if (_this->cbCapacity == 0 || _this->cbElementSize == 0) {
            rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
        }
    }
    if (!rv) {
        if (_this->cbSize >= _this->cbCapacity) {
            void* prev = _this->pList;
            _this->pList = realloc(_this->pList, (uintptr_t)_this->cbElementSize
                * (uintptr_t)((uintptr_t)_this->cbCapacity + SWS_VECTOR_CAPACITY));
            if (!_this->pList) {
                free(prev);
                _this->cbElementSize = 0;
                _this->cbCapacity = 0;
                _this->cbSize = 0;
                rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
            } else {
                _this->cbCapacity = _this->cbCapacity + SWS_VECTOR_CAPACITY;
            }
        }
    }
    if (!rv) {
        memcpy((BYTE*)_this->pList + (size_t)_this->cbSize * _this->cbElementSize, pElement,
            _this->cbElementSize);
        _this->cbSize++;
    }

    return rv;
}

void sws_vector_Clear(sws_vector* _this) {
    if (_this) {
#if defined(DEBUG) | defined(_DEBUG)
        printf("[sws] >> vector::free: %p\n", _this->pList);
#endif
        free(_this->pList);
        memset(_this, 0, sizeof(sws_vector));
    }
}

sws_error_t sws_vector_Initialize(sws_vector* _this, unsigned int cbElementSize) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (!rv) {
        if (!_this) {
            rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
        }
    }
    if (!rv) {
        _this->pList = calloc(SWS_VECTOR_CAPACITY, cbElementSize);
        if (!_this->pList) {
            rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
        }
#if defined(DEBUG) | defined(_DEBUG)
        printf("[sws] >> vector::alloc: %p\n", _this->pList);

#endif
        _this->cbElementSize = cbElementSize;
        _this->cbCapacity = SWS_VECTOR_CAPACITY;
        _this->cbSize = 0;
    }
    return rv;
}
