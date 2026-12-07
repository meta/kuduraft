// Copyright 2005 Google Inc.
//
// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.
//
// ---
//
//
// Buffer routines will copy to and from buffers without causing
// a bus error when the architecture requires differnt byte alignments
#pragma once

#include <cstdint>
#include "kudu/gutil/int128.h"
#include "kudu/gutil/port.h"

inline uint64_t gbswap64(uint64_t hostInt) {
#if defined(__GNUC__) && defined(__x86_64__) && !defined(__APPLE__)
  // Adapted from /usr/include/byteswap.h.  Not available on Mac.
  if (__builtin_constant_p(hostInt)) {
    return __bswap_constant_64(hostInt);
  } else {
    uint64_t result;
    __asm__("bswap %0" : "=r"(result) : "0"(hostInt));
    return result;
  }
#elif defined(bswap_64)
  return bswap_64(hostInt);
#else
  return static_cast<uint64_t>(bswap_32(static_cast<uint32_t>(hostInt >> 32))) |
      (static_cast<uint64_t>(bswap_32(static_cast<uint32_t>(hostInt))) << 32);
#endif // bswap_64
}

// Utilities to convert numbers between the current hosts's native byte
// order and little-endian byte order
//
// Load/Store methods are alignment safe
class LittleEndian {
 public:
  // Conversion functions.
#ifdef IS_LITTLE_ENDIAN

  static uint32_t toHost32(uint32_t x) {
    return x;
  }

  static uint64_t toHost64(uint64_t x) {
    return x;
  }

#elif defined IS_BIG_ENDIAN

  static uint32_t toHost32(uint32_t x) {
    return bswap_32(x);
  }

  static uint64_t toHost64(uint64_t x) {
    return gbswap64(x);
  }

#endif /* ENDIAN */

  // Functions to do unaligned loads and stores in little-endian order.
  static uint32_t load32(const void* p) {
    return toHost32(UNALIGNED_LOAD32(p));
  }

  static uint64_t load64(const void* p) {
    return toHost64(UNALIGNED_LOAD64(p));
  }
};

// Utilities to convert numbers between the current hosts's native byte
// order and big-endian byte order (same as network byte order)
//
// Load/Store methods are alignment safe
class BigEndian {
 public:
#ifdef IS_LITTLE_ENDIAN

  static uint32_t fromHost32(uint32_t x) {
    return bswap_32(x);
  }
  static uint32_t toHost32(uint32_t x) {
    return bswap_32(x);
  }

  static uint64_t toHost64(uint64_t x) {
    return gbswap64(x);
  }

#elif defined IS_BIG_ENDIAN

  static uint32_t fromHost32(uint32_t x) {
    return x;
  }
  static uint32_t toHost32(uint32_t x) {
    return x;
  }

  static uint64_t toHost64(uint64_t x) {
    return x;
  }

#endif /* ENDIAN */
  // Functions to do unaligned loads and stores in little-endian order.
  static uint32_t load32(const void* p) {
    return toHost32(UNALIGNED_LOAD32(p));
  }

  static void store32(void* p, uint32_t v) {
    UNALIGNED_STORE32(p, fromHost32(v));
  }

  static kudu::Uint128 load128(const void* p) {
    return kudu::Uint128(
        toHost64(UNALIGNED_LOAD64(p)),
        toHost64(UNALIGNED_LOAD64(reinterpret_cast<const uint64_t*>(p) + 1)));
  }
}; // BigEndian

// Network byte order is big-endian
using NetworkByteOrder = BigEndian;
