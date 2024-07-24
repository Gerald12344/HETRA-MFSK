# HETRA

Hetra is a new digital speech encoder and decoder for standard radios. It includes optional encryption.

## System

### Send

One frequency to send to a repeater

### Receive

One frequency to recieve from a repeater

## Packet

source: Int
destination: Int
dataType: Int
data: Int[512]
CRC: Int[8]
