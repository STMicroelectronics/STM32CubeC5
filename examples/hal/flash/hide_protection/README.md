<img src="doc/subbrand-stm32.svg" width="50" alt="STM32 Subbrand Logo"/>

# __Example: *hal_flash_hide_protection*__

**Example version:** 2.0.0

[![User Manual](doc/read_the-UM.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/index.html "An offline version is also available in the STM32Cube firmware package.")

How to configure and use the FLASH HAL API to manage the Hide Protection (HDP) and Extended Hide Protection (HDPEXT) areas of the internal Flash memory.


## __1. Detailed scenario__

__Initialization phase__: At the beginning of the main program, the `mx_system_init()` function is called to initialize the peripherals, the ROM memory, the system clock, and the SysTick.

The application executes the following __example steps__:

__Step 1__: Initializes the Flash instance.

__Step 2__: Verifies that the non_hdp_area, hdp_area, and hdpext_area sections contain the expected reference data before any HDP level transition and confirms that the reference functions located in non_hdp_area_code, hdp_area_code, and hdpext_area_code are executable at Level 1.

__Step 3__: Activates HDP level 2.

__Step 4__: Verifies that, after HDP activation (Level 2), the data in hdp_area are hidden and read back as zero, while the data in hdpext_area and non_hdp_area remain accessible, and functions in non_hdp_area_code and hdpext_area_code remain executable.

__Step 5__: Configures hdpext_area and activates HDP Level 3.

__Step 6__: Verifies that, after extended HDP activation (Level 3), the data in hdp_area and hdpext_area are hidden and read back as zero, while non_hdp_area remains accessible, and only the function in non_hdp_area_code remains executable.

__Step 7__: Deinitializes the Flash instance.


__End of example__: After __Step 7__, the example is completed.
The example status is reported via the variable **`ExecStatus`**, and the status LED remains turned on in case of success.

If you enable `USE_TRACE`, you can follow these execution steps in the terminal logs:

```text
[INFO] Step 1: Device initialization COMPLETED and the Flash access is unlocked.
[INFO] Step 2: Verification before protection COMPLETED.
[INFO] Step 3: Activation HDP at Level 2 PASSED.
[INFO] Step 4: Verification data and functions accessibility after protection Level 2 PASSED.
[INFO] Step 5: Activation extended HDP at Level 3 PASSED.
[INFO] Step 6: Verification data and functions accessibility after protection at Level 3 PASSED.
[INFO] Step 7: Device de-init COMPLETED.
...
```

You can also check the contents of the dedicated Flash memory areas after programming the example.

<details>
<summary> Expand this tab to visualize the architecture of the flash memory.</summary>

<!--
@startuml
@startditaa{doc/example_hal_flash_hide_protection.png}
                                        FLASH MEMORY
                              /-------------------------------\
                              |         Non HDP Area          |
                              |            one page           |
                              .                               .
                              +-------------------------------+
                              |        Extended HDP Area      |
                              |            one page           |
                              .                               .
                              +-------------------------------+
                              |            HDP Area           |
                              |            one page           |
                              .                               .
                              +-------------------------------+
                              |                               |
                              |                               |
                              .                               .
                              |            ROM Area           |
                              .                               .
                              |                               |
                              |                               |
                              \-------------------------------/
@endditaa
@endumldd
-->

![example_hal_flash_hide_protection](doc/example_hal_flash_hide_protection.png)
</details>


## __2. Example configuration__

[![Configuration Manual](doc/configure_with-ConfigurationMa.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/configure/config_toc.html "An offline version is also available in the Cube firmware package.")


## __3. Hardware environment and setup__

### __3.1. Generic Setup__

Before running the example, ensure that the Flash HDP bank is activated through Option Bytes. Follow these steps:

- Connect the device to *STM32CubeProgrammer*.
- Go to *Option bytes*.
- Select *Flash HDP bank 1*.
- Set *HDP1_STRT* and *HDP1_END* to the following value in the Option Bytes:

On STM32 series, the three last pages of Flash Bank 1 are used, with one page reserved for each protection area.

### __3.2. Specific board setups__

This section describes the exact hardware configurations of your project.

<details>
  <summary>On STM32C5 series.</summary>
  <details>
    <summary>On board NUCLEO-C542RC.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C562RE.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>

  <details>
    <summary>On board NUCLEO-C5A3ZG.</summary>

  |  MCU pin  |  Signal name  |  User Label   |
  |:---------:|:-------------:|:-------------:|
  |    PA5    |     GPIO      | MX_STATUS_LED |
  |    PH0    |  RCC_OSC_IN   |       -       |
  |    PH1    |  RCC_OSC_OUT  |       -       |
  |    PA2    |   USART2_TX   |       -       |

  </details>
</details>


## __4. Troubleshooting__

[![Troubleshooting](doc/debug_with-Troubleshooting.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/debug/debug_toc.html "An offline version is also available in the Cube firmware package.")

Here are the points of attention for this specific example:

1. The Flash memory layout, the linker file, and the Option Bytes configuration must be fully consistent. The HDP start and end pages defined in the Option Bytes must match the memory regions reserved in the linker file and the page indices used in the application code.

2. Any code that must remain executable after an HDP level transition must be placed in the corresponding code section (non_hdp_area_code, hdp_area_code, or hdpext_area_code) and therefore in a region that remains accessible after that transition.

3. Data in a hidden area is read as zero.

4. Place functions in a code section that remains accessible at the required HDP level. Calling a function from a hidden area may trigger a BUS ERROR.


## __5. See Also__

[![SeeAlso](doc/go_further_with-STM32.svg)](https://dev.st.com/stm32cube-docs/examples/arch-v1/en/more/more_toc.html "An offline version is also available in the Cube firmware package.")


The documentation of the drivers of the relevant STM32 series contains more detailed information.

For instance for the STM32C5 series: [HAL documentation](https://dev.st.com/stm32cube-docs/stm32c5xx-hal-drivers/latest/en/index.html).

More information about the STM32 ecosystem can be found in the [STM32 MCU Developer Zone](https://www.st.com/content/st_com/en/stm32-mcu-developer-zone/embedded-software.html).


## __6. License__

Copyright (c) 2026 STMicroelectronics.

This software is licensed under terms that can be found in the LICENSE file in the root directory
of this software component.
If no LICENSE file comes with this software, it is provided AS-IS.
