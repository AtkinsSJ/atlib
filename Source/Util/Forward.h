/*
 * Copyright (c) 2025-2026, Sam Atkins <sam@samatkins.co.uk>
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#pragma once

#include <Util/Basic.h>

class Allocator;
class BitArray;
class BitArrayIterator;
class Blob;
struct DateTime;
class Lexer;
class LineReader;
class Matrix4;
class MemoryArena;
struct Padding;
class Properties;
class Random;
class RawAllocator;
class Rect2;
class Rect2I;
class String;
class StringBase;
class StringTable;
class StringView;
struct V2;
struct V2I;
struct V3;
struct V4;

// FIXME: Actual error type
using Error = String;

template<typename T>
class Array;

template<typename T>
class Array2;

template<typename T>
class ErrorOr;

template<typename T>
class Indexed;

template<typename T>
class Optional;

template<typename T>
class OwnedPtr;

template<typename T>
class OwnedRef;

template<typename T>
class Queue;

template<typename T>
class Ref;

template<typename T>
class Span;

template<typename T>
class Stack;

template<typename T>
using ReadonlySpan = Span<T const>;

template<typename T>
class Position;
using IntPosition = Position<s32>;
using FloatPosition = Position<float>;
