# UART TxRx Driver with LED Control

This project implements a bare-metal UART (Universal Asynchronous Receiver-Transmitter) driver for the STM32F446RE microcontroller, based on learned concepts from online resources. It includes added functionality to control an LED connected to GPIO pin PA5 via serial input received through UART2.

## Features

- **UART Communication**: Full-duplex UART2 communication at 115200 baud rate (both transmit and receive enabled simultaneously).
- **LED Control**: Control an LED on PA5 using simple serial commands:
  - Send '1' to turn the LED ON.
  - Send '2' to turn the LED OFF.
  - Send '3' to toggle the LED state.
- **Bare-Metal Implementation**: No use of STM32 HAL or other libraries; direct register manipulation for educational and low-level control purposes.
- **Modular Design**: Separated UART driver functions for easy reuse and maintenance.

## Hardware Requirements

- STM32F446RE Nucleo board or equivalent.
- LED connected to PA5 (with appropriate resistor).
- USB-to-UART converter for serial communication (e.g., connected to PA2/PA3 for UART2).
- Development environment: STM32CubeIDE or ARM GCC toolchain.

## Software Requirements

- ARM GCC compiler.
- STM32CubeIDE (for flashing and debugging).
- Serial terminal software (e.g., PuTTY, Tera Term) to send commands.

## Project Structure

- `Src/main.c`: Main application code with GPIO setup, UART initialization, and LED control logic.
- `Src/uart.c`: UART driver implementation.
- `Inc/UART.h`: Header file with UART function declarations.
- `Startup/`: Startup code for the microcontroller.
- `Debug/`: Build artifacts (excluded from version control).
- Linker scripts and project configurations for STM32F446RE.

## Setup and Build Instructions

1. **Clone or Download the Repository**:
   ```
   git clone https://github.com/yourusername/UART_TxRx_Driver.git
   cd UART_TxRx_Driver
   ```

2. **Open in STM32CubeIDE**:
   - Import the project into STM32CubeIDE.
   - Ensure the target is set to STM32F446RE.

3. **Build the Project**:
   - Clean and build the project in STM32CubeIDE.

4. **Flash to the Board**:
   - Connect the STM32 board via ST-Link.
   - Flash the generated .elf file using STM32CubeIDE or OpenOCD.

## Usage

1. **Connect Hardware**:
   - Connect an LED to PA5.
   - Connect UART2 pins (PA2 TX, PA3 RX) to a USB-to-UART adapter.
   - Open a serial terminal and connect to the COM port at 115200 baud, 8N1.

2. **Run the Program**:
   - After flashing, the program initializes UART and GPIO.
   - Send characters via the serial terminal:
     - '1': LED turns ON.
     - '2': LED turns OFF.
     - '3': LED toggles (with a short delay for visibility).

3. **Observe Output**:
   - The LED state changes based on input.
   - No output is sent back; it's a receive-only control system.

## Code Explanation

### Main Function (`main.c`)
- Enables GPIOA clock and sets PA5 as output for the LED.
- Initializes UART2 for Tx/Rx.
- Enters an infinite loop to read UART input and control the LED accordingly.

### UART Driver (`uart.c`)
- `uart2_Rxtx_init()`: Configures GPIO pins for UART2 (PA2 TX, PA3 RX), enables clocks, sets baud rate, and enables UART.
- `uart2_Read()`: Reads a character from UART2 receive buffer.
- `uart2_write()`: Writes a character to UART2 transmit buffer (used for printf redirection).
- Baud rate calculation and setup functions for accurate timing.

### Key Registers and Bits
- GPIOA: For LED control.
- USART2: For UART operations.
- RCC: For enabling peripheral clocks.

## Learning Outcomes

This project demonstrates:
- Low-level embedded programming on ARM Cortex-M microcontrollers.
- UART protocol implementation.
- GPIO manipulation for digital output.
- Serial communication handling.
- Modular code structure in C.

## License

This project is for educational purposes. Feel free to use and modify as needed.

## Author

Developed based on learned concepts from online resources, with added LED control features for demonstration.

## Hardware Requirements

- STM32F446RE Nucleo board or equivalent.
- LED connected to PA5 (with appropriate resistor).
- USB-to-UART converter for serial communication (e.g., connected to PA2/PA3 for UART2).
- Development environment: STM32CubeIDE or ARM GCC toolchain.

## Software Requirements

- ARM GCC compiler.
- STM32CubeIDE (for flashing and debugging).
- Serial terminal software (e.g., PuTTY, Tera Term) to send commands.

## Project Structure

- `Src/main.c`: Main application code with GPIO setup, UART initialization, and LED control logic.
- `Src/uart.c`: UART driver implementation.
- `Inc/UART.h`: Header file with UART function declarations.
- `Startup/`: Startup code for the microcontroller.
- `Debug/`: Build artifacts (excluded from version control).
- Linker scripts and project configurations for STM32F446RE.

## Setup and Build Instructions

1. **Clone or Download the Repository**:
   ```
   git clone https://github.com/yourusername/UART_TxRx_Driver.git
   cd UART_TxRx_Driver
   ```

2. **Open in STM32CubeIDE**:
   - Import the project into STM32CubeIDE.
   - Ensure the target is set to STM32F446RE.

3. **Build the Project**:
   - Clean and build the project in STM32CubeIDE.

4. **Flash to the Board**:
   - Connect the STM32 board via ST-Link.
   - Flash the generated .elf file using STM32CubeIDE or OpenOCD.

## Usage

1. **Connect Hardware**:
   - Connect an LED to PA5.
   - Connect UART2 pins (PA2 TX, PA3 RX) to a USB-to-UART adapter.
   - Open a serial terminal and connect to the COM port at 115200 baud, 8N1.

2. **Run the Program**:
   - After flashing, the program initializes UART and GPIO.
   - Send characters via the serial terminal:
     - '1': LED turns ON.
     - '2': LED turns OFF.
     - '3': LED toggles (with a short delay for visibility).

3. **Observe Output**:
   - The LED state changes based on input.
   - No output is sent back; it's a receive-only control system.

## Code Explanation

### Main Function (`main.c`)
- Enables GPIOA clock and sets PA5 as output for the LED.
- Initializes UART2 for Tx/Rx.
- Enters an infinite loop to read UART input and control the LED accordingly.

### UART Driver (`uart.c`)
- `uart2_Rxtx_init()`: Configures GPIO pins for UART2 (PA2 TX, PA3 RX), enables clocks, sets baud rate, and enables UART.
- `uart2_Read()`: Reads a character from UART2 receive buffer.
- `uart2_write()`: Writes a character to UART2 transmit buffer (used for printf redirection).
- Baud rate calculation and setup functions for accurate timing.

### Key Registers and Bits
- GPIOA: For LED control.
- USART2: For UART operations.
- RCC: For enabling peripheral clocks.

## Learning Outcomes

This project demonstrates:
- Low-level embedded programming on ARM Cortex-M microcontrollers.
- UART protocol implementation.
- GPIO manipulation for digital output.
- Serial communication handling.
- Modular code structure in C.

## License

This project is for educational purposes. Feel free to use and modify as needed.

## Author

[Your Name] - Developed as part of embedded systems learning.</content>
<filePath">e:\Projects\bare metal\UART_TxRx_Driver2\README.md