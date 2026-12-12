# Phase 04 - Base Station Processing

## Overview
This phase improves the NEXUS Base Station by adding request validation, processing, acknowledgment, and duplicate detection.

## Features
- Incoming packet validation.
- Message type identification.
- Emergency and Help request handling.
- ACK response to the Transmitter.
- Duplicate request detection.
- LED status indication.
- Request processing on the Receiver.

## Duplicate Detection
The Receiver checks incoming message IDs to prevent processing the same request more than once.

## Hardware
- ESP32 DevKit V1.
- LoRa SX1278.
- Emergency LED.
- Help LED.

## Project Files
- `receiver.ino`: Base Station Receiver implementation.
- `# Phase 04 – Base Station Processing.md`: Phase documentation.
- `# Phase 04 – Receiver Code Document.md`: Receiver code documentation.
- `Screenshots/`: Simulation test results.