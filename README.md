# POS Simulator - ISO 8583 System

A POS (Point of Sale) terminal simulator implementing the ISO 8583 financial transaction protocol for embedded systems.

## Features

### Core Components

1. **ISO 8583 Message Processing**
   - MTI 0200 (request) and 0210 (response) support
   - Automatic bitmap generation and interpretation
   - Required fields: 2, 3, 4, 7, 11, 12, 37, 41, 49, 128
   - Static buffer implementation (max 512 bytes)

2. **Luhn Algorithm Validation**
   - PAN (Primary Account Number) validation

3. **Finite State Machine (FSM)**
   - Complete transaction flow: `IDLE → CARD → ISO_SEND → WAIT_RESP → {APPROVED | DECLINED}`
   - Automatic timeout handling with reversal
   - Clear state transition logic

4. **Secure Logging System**
   - Virtual flash memory simulation (4KB)
   - PAN masking for PCI DSS compliance
   - XOR encryption for data protection
   - Circular buffer implementation

5. **Tests**
   - Tests all the topics above

6. **CLI Interface**
   - Interactive mode for testing
   - Demo mode for transaction simulation
   - Log viewing and management

## Technical Specifications

### ISO 8583 Implementation

Based on the [ISO 8583 standard](https://en.wikipedia.org/wiki/ISO_8583), this implementation supports:

- **Message Type Indicator (MTI)**: 0200 (request), 0210 (response)
- **Bitmap**: Primary bitmap for fields 1-64
- **Data Elements**: All required fields for POS transactions
- **Encoding**: ASCII-based with length indicators

### Security Features

- **PAN Masking**: Shows only first 6 and last 4 digits
- **Encryption**: XOR-based encryption for flash storage
- **No Data Leakage**: Sensitive data never exposed in plain text

### Memory Management

- **Static Buffers**: No dynamic memory allocation
- **Fixed Size**: Maximum 512 bytes per ISO message
- **Flash Simulation**: 4KB virtual flash memory

## Building and Installation

### Prerequisites

- GCC compiler with C99 support
- Make build system

### Quick Start

```bash
# Build the project
make

# Run demo mode
make demo

# Run tests
make test

# Run Luhn algorithm tests
make test_luhn

# Run PAN masking tests
make test_pan_masking

# Run FSM tests
make test_fsm

# Run ISO8583 tests
make test_iso8583

# Run Flash memory tests
make test_flash

# Run interactive mode
make interactive

# Clean build artifacts
make clean

# Show all available targets
make help
```

## Usage

### Command Line Interface

```bash
# Interactive mode (default)
./pos_simulator

# Demo mode
./pos_simulator demo

# Test mode
./pos_simulator test

# Help
./pos_simulator help
```

### Interactive Commands

```
pos> demo    # Run demonstration transaction
pos> test    # Run automated tests
pos> logs    # View transaction logs
pos> clear   # Clear all logs
pos> help    # Show help
pos> exit    # Exit simulator
```

### Demo Mode

The demo mode simulates a complete POS transaction:

1. **Card Insertion**: Simulates card reader
2. **PAN Validation**: Uses Luhn algorithm
3. **ISO Message**: Builds MTI 0200 request
4. **Network Simulation**: Simulates host response
5. **State Transitions**: Follows FSM flow
6. **Logging**: Securely logs transaction

## Testing

### Automated Test Suite

The test suite covers:

- **Luhn Algorithm**: Valid/invalid PAN testing
- **PAN Masking**: Security compliance
- **ISO 8583**: Message building and parsing
- **FSM**: State transitions and events
- **Flash Memory**: Read/write operations
- **Logging**: Secure storage and retrieval

### Test Coverage

```bash
make test
```

### State Machine Flow

The FSM follows this flow as defined in `docs/fsm.puml`:

```
IDLE → CARD → ISO_SEND → WAIT_RESP → {APPROVED | DECLINED | TIMEOUT}
  ↑                                                  ↓
  ←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←←
```

## References

- [ISO 8583 Standard](https://en.wikipedia.org/wiki/ISO_8583)
- [Luhn Algorithm](https://en.wikipedia.org/wiki/Luhn_algorithm)
