#pragma once

#include "test_logic.h"

// 7.5% accuracy
#define ANALOG_L (1.0f - 0.075f)
#define ANALOG_H (1.0f + 0.075f)
// 10% for low voltage
#define ANALOG_H_FOR_LOW_VOLTAGE (1.0f + 0.12f)

#define HELLEN_VBATT_MULT 5.835f
#define HELLEN_R 4700
#define ALPHA2CH_R 2700
#define MRE_DEFAULT_AT_PULLUP 2700
#define PROTEUS_R 2700
#define PROTEUS_VBATT_MULT 9.2f
// GM E78: battery divider 51/8192*4095/5, from the OEM boot code scaling.
#define E78_VBATT_MULT 5.10f
// Match the separate E78 firmware thermistor assumptions.
// CLT remains an unverified GM E38 value; its bench input is near 5 V.
#define E78_CLT_R 5230
// IAT inferred from ~1.69 V with the fixture's assumed 1 kohm load.
// TODO: verify the physical pull-up, fixture load and connector voltage.
#define E78_IAT_R 2000
// GPEC2A/GPEC2 CLT and IAT ranges are NOT derived from CLT_VALUE/IAT_VALUE:
// STIM B-pad references are fixed resistor-divider voltages, not a
// resistive thermistor emulation. Their finite output resistance matters
// under ECU input loading. The ranges use measured raw voltages in
// test_logic_gpec2a.cpp /
// test_logic_gpec2.cpp. (The former GPEC2A_CLT_R/IAT_R and GPEC2_CLT_R/IAT_R
// placeholders were unused after that and are removed.)
// GPEC2A VBatt sense divider: matches rusefi-gpec2a board_configuration.cpp
// GPEC2A_VBATT_DIVIDER (vbattDividerCoeff). Bench 2026-11-26: a known 15.99 V
// supply read 4.686 V at the ADC -> true divider ~3.41, so 3.35 reads ~1.8% low.
// Keep equal to the firmware coeff so the tester checks what the ECU reports.
#define GPEC2A_VBATT_MULT 3.35f

#define Vdivider 5.0f
#define IAT_VALUE(r) (Vdivider * 1000/(1000+r))
#define CLT_VALUE(r) (Vdivider * 2000/(2000+r))

// normal atmospheric pressure is 101.3 kPa
// transfer function taken from https://www.nxp.com/docs/en/data-sheet/MPXH6400A.pdf
#define MAP_MPX6400_VALUE (5.0f * (0.002421 * 101.3 - 0.00842))

// Channel 24 (RAW_LUA_ANALOG_2 byte 0) is the ECU barometric pressure, sent as kPa / 50
// in the usual byte encoding - see QC_BARO_KPA_PER_VOLT in rusefi can_bench_test.cpp.
// The result is in kPa, not volts. Bench QC accepts 95..110 kPa;
// a missing or dead sensor reports zero.
#define BARO_CHANNEL { "BARO", 50.0f, 95.0f, 110.0f }

#define VOLT_7B 0.5f
#define VOLT_8B 0.6f

#define R_PARALLEL(R1, R2)	((R1 * R2) / (R1 + R2))

#define PULLED_UP_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) \
			(Vdivider * RESISTOR_DIVIDER_LOWER_SIDE \
				/ (R_PARALLEL(RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) + RESISTOR_DIVIDER_LOWER_SIDE))

#define PULLED_DOWN_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) \
			(Vdivider * R_PARALLEL(RESISTOR_DIVIDER_LOWER_SIDE, RESISTANCE) \
				/ (RESISTOR_DIVIDER_UPPER_SIDE + R_PARALLEL(RESISTOR_DIVIDER_LOWER_SIDE, RESISTANCE)))

#define PULLED_DOWN_RANGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) \
			/* mult*/1, \
			(0.937f* PULLED_DOWN_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE)), \
			1.05f*PULLED_DOWN_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE)

// Same divider model as PULLED_DOWN_RANGE but with the symmetric +/-7.5% ANALOG
// band instead of -6.3/+5%. For a rig whose TPS/PPS inputs read a consistent few
// percent high of the ideal divider (GPEC2A 2026-11-26: all four ~1.4..5.2% high,
// a systematic offset; raw-byte ADC quantization alone is +/-2.3%), the tighter
// +5% ceiling clips them even on the correct stim pad.
#define PULLED_DOWN_RANGE_ANALOG(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) \
			/* mult*/1, \
			(ANALOG_L * PULLED_DOWN_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE)), \
			(ANALOG_H * PULLED_DOWN_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE))

#define PULLED_UP_RANGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE) \
			/* mult*/1, \
			(0.937f* PULLED_UP_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE)), \
			1.05f*PULLED_UP_VOLTAGE(RESISTOR_DIVIDER_LOWER_SIDE, RESISTOR_DIVIDER_UPPER_SIDE, RESISTANCE)


// usually TPS1
#define UP_7B 820.0f
#define DOWN_7B 100.0f

// usually MAP
#define UP_8B 820.0f
#define DOWN_8B 120.0f

#define UP_9B 510.0f
#define DOWN_9B 100.0f

// uses AV_1
#define UP_10B 470.0f
#define DOWN_10B 100.0f

// uses AV_2
#define UP_11B 820.0f
#define DOWN_11B 220.0f

#define UP_12B 820.0f
#define DOWN_12B 330.0f

#define UP_13B 470.0f
#define DOWN_13B 220.0f

#define UP_14B 820.0f
#define DOWN_14B 510.0f

#define MAP_R 10000.0f

#define VOLT_9B 0.8f
#define VOLT_10B 0.9f
#define VOLT_11B 1.1f
#define VOLT_12B 1.4f
#define VOLT_13B 1.6f
#define VOLT_14B 1.9f

#define VOLT_23C 2.1f
#define VOLT_24C 2.5f
#define VOLT_25C 2.9f
#define VOLT_26C 3.1f
#define VOLT_27C 3.4f
#define VOLT_28C 3.8f

BoardConfig makeHarleyBoardConfig();
BoardConfig makeHarley54BoardConfig();
BoardConfig makeMinimalHarleyBoardConfig();
BoardConfig makeNissan121BoardConfig();
BoardConfig makeNissanZ31BoardConfig();
BoardConfig makeE78BoardConfig();
BoardConfig makeGpec2aBoardConfig();
BoardConfig makeGpec2BoardConfig();
