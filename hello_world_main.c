#include <locale.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/types.h>

/*  A helper function defined outside "app_main()" or it is called Global Scope. This prints 
   the binary representation of an 8-bit unsigned integer. */

void printBinary(uint8_t value) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
    }
    printf("\n");
}

void app_main(void)  {

  /* | Field | Positions | Allowed Values | Requested Value |
     |======================================================|
     | Mode  |   7 - 6   |      0 - 2     |        3        | 
     | Speed |   5 - 3   |      0 - 5     |        5        |
     | Output|   2 - 0   |      0 - 7     |        6        | */

  uint8_t config = 0b10110110;  // Given configuration

/* 'uint8_t newConfig = config;' Declares a new 8-bit unsigned integer variable named 'newConfig' and initializes
   it with the current value of 'config'. This creates a separate copy of the original configuration. The purpose is to
   preserve the original value of 'config' while allowing 'newConfig' to undergo modifications based on the requested
   Mode, Speed, and Output values.  */

  uint8_t newConfig = config;
// Requested Value.
  uint8_t modeRequested = 3;
  uint8_t speedRequested = 5;
  uint8_t outputRequested = 6;

/*  This local scope checks the request value if it is less than or equal to.
   If the requested value is less than or equal, requested value is inserted in its
   desired 8 bit configuration positon. Else, if the requested value exceeds its allowed value,
   the configuration remains unchanged. Lets analyse the following code: */

  if (modeRequested <= 2)  {          // Checks if modeRequested variable is less than or equal to 2.
   
    /*  If the follwing condition is met, the program proceeds to clear the current mode bits (bits 6 and 7) 
       using a bitmask. (Bitmask is a pattern of binary digits used to isolate, read, modify, or clear specific bits
       inside a larger binary number without affecting neighbouring bits.).

        Bitmask "uint8_t modeMask = (0b11U << 6);"
       tells the program that unsigned integer 8-bit modeMask in bits 6 and 7 is set to 11000000. Then, "config &= ~(modeMask);" 
       inverts modeMask from 11000000 to 00111111 and with the use of bitwise logic AND '&', config becomes 00110110.
       Lastly, "config |= (modeRequested << 6);" moves the modeRequested (which holds a value of 3) by 6 bits and sets the bit configuration
       using bitwise gate OR '|'. The Output will be "Mode Request Valid" and prints in the serial monitor. */

    uint8_t modeMask = (0b11U << 6);    
    config &= ~(modeMask);
    config |= (modeRequested << 6);
    printf("Mode Request Valid \n");
  } else {

    // If the following condition is not met, bits inside the configuration remains unchanged and safely runs to the next program.
    printf("Mode Request Invalid \n");  // Prints in the serial monitor.
  }

// The following programs below still applies our explainations. This time, 'newConfig' variable is used.
  if (speedRequested <= 5)  {
    uint8_t speedMask = (0b111U << 3);
    newConfig &= ~(speedMask);
    newConfig |= (speedRequested << 3);
    printf("Speed Request Valid \n");
  } else {
    printf("Speed Request Invalid \n");
  }

  if (outputRequested <= 7)  {
    uint8_t outputMask = (0b111 << 0);  /* Additionaly and its very important skill. Since 0b111 is set to bit position 0, we can
                                           just write: "uint8_t outputMask = (0b111U);" no need for ('<<'). both are still correct */                  
    newConfig &= ~(outputMask);     
    newConfig |= (outputRequested);                                  
    printf("Output Request Valid \n");

  } else {
    printf("Output Request Invalid");
  }

// Serial Output
  printf("Initial Configuration: \n");        
  printBinary(config);  // function call that will print binaries of 1s and 0s
  printf("Hexadecimal: 0x%02X \n", config);  // Prints Hexadecimal
  printf("Decimal: %u \n", config);  // Prints Decimal
  printf("\n");
  printf("Configuration Update: \n");
  printBinary(newConfig); // function call
  printf("Hexadecimal: 0x%02X \n", newConfig);
  printf("Decimal: %u \n", newConfig);
}     