// SPDX-License-Identifier: GPL-3.0-only
// The free memory that everything can use. ESP.getFreeHeap() also counts about 50 KB that can only be read and written
// in whole words, which texts, network and encryption cannot use.
#pragma once
#include <esp_heap_caps.h>

inline size_t freeMemory() { return heap_caps_get_free_size(MALLOC_CAP_8BIT); }
inline size_t lowestMemory() { return heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT); }  // since the start
inline size_t largestBlock() { return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT); }
