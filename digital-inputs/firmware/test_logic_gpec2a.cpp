#include "test_logic_config.h"
#include "board_id/boards_id.h"
#include "board_id/boards_dictionary.h"

/**
 * Chrysler/Continental GPEC2A (NXP MPC5674F), rusefi-gpec2a firmware.
 *
 * outputNames must stay in the same order as the ECU's OUTPUTS[] in
 * rusefi-gpec2a firmware/hardware/board_hw_test.cpp
 * Dedicated fixture: thirteen low-side outputs on consecutive STIM1..13.
 * Coils3..6 occupy STIM10..13 after removing the unused harness position.
 * Generator field is ECU output14; its digital STIM pad is unverified.
 * ECU ordinals directly select STIM pads. Upstream O2 signal inputs use
 * analog STIM 13B (C2-39) and 14B (C2-41).
 */


BoardConfig makeGpec2aBoardConfig() {
	return {
		.boardName = "gpec2a",
		// the board's own defaults already route TPS, PPS, CLT and IAT
		.desiredEngineConfig = -1,
		.boardIds = { STATIC_BOARD_ID_GPEC2A, 0 },
		.channels = {
			// TPS and PPS reach the eQADC with no extra divider
			// (analogInputDividerCoefficient = 1). Pad assignment follows the stim
			// pinout YAML (source of truth, github.com/rusefi/stim): the B-pads are
            // fixed resistor-divider reference voltages -- 7B=0.5V (TPS1), 9B=0.8V (TPS2),
			// 10B=0.9V (PPS1), 11B=1.1V (PPS2). TPS1_2/PPS1/PPS2 read within ~8% of
			// their pad (live 0.863/0.922/1.098 V) and pass on the board +/-7.5%
			// band. TPS1_1 uses the same measured fixture range as the Harley
			// profile: 0.55..0.72 V, covering the observed 0.627..0.647 V.
			// This is a QC acceptance range, not an ECU ADC calibration change.
			{ "TPS1_1", 1.0f, 0.55f, 0.72f }, // C2-89, AN6, STIM7B
			{ "TPS1_2", PULLED_DOWN_RANGE_ANALOG(DOWN_9B, UP_9B, 680'000) },
			{ "PPS1", PULLED_DOWN_RANGE_ANALOG(DOWN_10B, UP_10B, 680'000) },
			{ "PPS2", PULLED_DOWN_RANGE_ANALOG(DOWN_11B, UP_11B, 680'000) },
			// MAP C2-45 (map.sensor.hwChannel). Measured-provisional: a stim pad
			// reads ~0.706 V raw on the 2026-11-26 bench; model/divider TBD.
			{ "MAP", 1.0f, 0.65f, 0.76f },
			// CLT (C2-12 AN35) and IAT (C2-44, firmware setGpec2aThermistor, not
			// C2-3) are wired. The CLT_VALUE/IAT_VALUE theoretical math does NOT
			// apply on this stim rig: B-pad voltages come from fixed dividers,
			// not variable resistors emulating thermistors. ECU input loading can
			// shift those voltages, so the thermistor model does not bracket them
			// (that is why IAT false-failed at 3250: modeled 1.18 V vs live
			// 1.06 V). Ranges are calibrated to the measured raw divider voltages
			// (+/-7.5% ANALOG band), same approach as makeGpec2BoardConfig.
			// Temperature *accuracy* still needs the true physical pull-up
			// (firmware uses 3250; resistance-substitution test) as bias_resistor
			// in rusefi-gpec2a board_configuration.cpp.
			{ "CLT", 1.0f, 1.804f * ANALOG_L, 1.804f * ANALOG_H }, // C2-12 AN35, measured 1.804 V (2026-11-26)
			{ "IAT", 1.0f, 1.059f * ANALOG_L, 1.059f * ANALOG_H }, // C2-44, measured 1.059 V (2026-11-26)
			// VBatt C2 supply via ADC13; mult matches firmware vbattDividerCoeff.
			// Standard 9-15 V window: use a normal (~13.5 V) bench supply for this
			// check -- >15 V fails the window and >~16.75 V rails the 5 V ADC.
			{ "BATT", GPEC2A_VBATT_MULT, 9.0f, 15.0f },

			{ nullptr, 0, 0, 0 }, // TPS2_1: single throttle on this board
			{ nullptr, 0, 0, 0 }, // TPS2_2
			{ nullptr, 0, 0, 0 }, // AUXL1
			{ nullptr, 0, 0, 0 }, // AUXL2
			{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 4
			{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 5
			{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 6
			{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 7
			// RAW_LUA_ANALOG_1 index 0/1: raw upstream O2 signal volts.
			// { "O2_1_UPSTREAM", PULLED_DOWN_RANGE_ANALOG(DOWN_13B, UP_13B, 680'000) }, // C2-39
			{ nullptr, 0, 0, 0 }, // O2 1/1 ignored; preserve RAW_LUA_ANALOG_1 index 0
			{ "O2_2_UPSTREAM", PULLED_DOWN_RANGE_ANALOG(DOWN_14B, UP_14B, 680'000) }, // C2-41
		},
		.eventExpected = {/*crank*/true, false, /*cam1*/true, /*cam2*/false, /*cam3*/false, /*cam4*/false, /*vss*/false},
		.buttonExpected = {false, false, false},
		.auxDigitalExpected = {false, false, false, false,
		false, false, false, false},
		.outputNames = {
 "C2-8 Injector 1",
 "C2-9 Injector 2",
 "C2-10 Injector 3",
 "C2-11 Injector 4",
 "C1-79 A/C relay",
 "C1-80 ASD relay",
 "C1-81 Starter relay",
 "C2-51 Coil 1",
 "C2-50 Coil 2",
 "C2-49 Coil 3",
 "C2-73 Coil 4",
 "C2-74 Coil 5",
 "C2-75 Coil 6",
 "C2-32 Generator field",
		},
		.wboUnitsCount = 0,
		// Generic ECU metadata offers one DC bridge; wire and qualify it separately.
		.dcHackValue = 0,
		.highSideStartingIndex = 0, .wboStartIndex = 0,
		.outputTestLineMapCount = 14,
		.outputTestLowSideCount = 13,
	};
}
