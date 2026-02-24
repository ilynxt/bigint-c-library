# BigInt Library in C

Implementation of arbitrary-precision integer arithmetic in C.

## Overview

This project implements a custom `LargeINT` structure to handle integers larger than standard C numeric limits.

Numbers are stored digit by digit inside a fixed-size array, allowing manual implementation of arithmetic operations.

## Features

- Construction from string
- Custom integer printing
- Addition with carry handling
- Naive multiplication algorithm
- Manual memory handling
- Removal of non-significant leading zeros

## Technical Concepts Used

- Struct design in C
- Array-based number storage
- Pointer manipulation
- Carry management in arithmetic operations
- Nested loop multiplication logic
- Basic algorithm design

