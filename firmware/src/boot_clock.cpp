// SPDX-License-Identifier: GPL-3.0-only
// After a restart the boot loader may leave the processor at 240 MHz. ESP-IDF then switches it to 160 MHz, and Arduino
// back to 240. On some chips the first step stops the processor (ESP32 errata, "CPU frequency switch from 240 MHz"): every third
// restart hung for 9 seconds until the watchdog came, and a new firmware on probation was thrown away because of that.
// So the first switch is left out if the processor already has its final speed. The linker puts this function
// in front of the real one, see platformio.ini.
#include <Arduino.h>
#include <esp_rom_sys.h>
#include <soc/rtc.h>

extern "C" void __real_rtc_clk_cpu_freq_set_config(const rtc_cpu_freq_config_t *config);

extern "C" void IRAM_ATTR __wrap_rtc_clk_cpu_freq_set_config(const rtc_cpu_freq_config_t *config) {
    constexpr uint32_t FINAL_MHZ = F_CPU / 1000000;
    static bool started = false;
    if (!started) {
        started = true;
        rtc_cpu_freq_config_t now;
        rtc_clk_cpu_freq_get_config(&now);
        if (now.source == SOC_CPU_CLK_SRC_PLL && now.freq_mhz == FINAL_MHZ) {
            esp_rom_set_cpu_ticks_per_us(FINAL_MHZ);
            return;
        }
    }
    __real_rtc_clk_cpu_freq_set_config(config);
}
