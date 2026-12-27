#pragma once

// https://en.wikipedia.org/wiki/C_data_types
typedef unsigned char       byte;
typedef unsigned short      word;
typedef unsigned           dword;
typedef unsigned long long qword;

static_assert(sizeof( byte) == 1);
static_assert(sizeof( word) == 2);
static_assert(sizeof(dword) == 4);
static_assert(sizeof(qword) == 8);

#pragma GCC poison int


//#define nil *0;

//TODO CLAMP MACRO
