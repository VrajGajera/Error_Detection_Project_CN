Error Detection Algorithms in C

A simple C language terminal-based program that demonstrates four important error detection techniques used in computer networks and data communication.

This project allows users to input binary data and simulate how different error detection algorithms work.

Algorithms Implemented

The program includes the following techniques:

VRC (Vertical Redundancy Check)

LRC (Longitudinal Redundancy Check)

CRC (Cyclic Redundancy Check)

Checksum

Each algorithm works with pure binary input and output using a simple terminal interface.

Project Features

Pure C language implementation

Binary input validation

Step-by-step calculation display

Interactive menu driven program

Shows transmitted data

Performs error verification

Suitable for Computer Networks / Data Communication lab

Program Menu

When you run the program, the following menu appears:

1. VRC
2. LRC
3. CRC
4. Checksum
5. Exit

User selects the desired algorithm and enters binary inputs.

Algorithm Explanation
1. VRC (Vertical Redundancy Check)

VRC adds a parity bit to each data word.

Types:

Even Parity

Odd Parity

Example:

Data Word : 1010110
Number of 1s = 4

Even Parity → Parity Bit = 0
Odd Parity  → Parity Bit = 1
2. LRC (Longitudinal Redundancy Check)

LRC is also known as 2D parity checking.

Process:

First calculate VRC for each row

Then calculate LRC for each column

It forms a matrix of bits and detects errors across rows and columns.

3. CRC (Cyclic Redundancy Check)

CRC is a powerful polynomial division based error detection method.

Steps:

Take binary data

Append zeros equal to generator degree

Perform modulo-2 division

Remainder becomes the CRC bits

Append remainder to data → Codeword

Receiver verifies the codeword using the same generator.

4. Checksum

Checksum is commonly used in network protocols (IP, TCP, UDP).

Steps:

Divide data into fixed-size segments

Perform one’s complement addition

Take one’s complement of the final sum

Append it as checksum

Receiver repeats the process to verify errors.

File Structure
error-detection-c/
│
├── error_detection.c
└── README.md
