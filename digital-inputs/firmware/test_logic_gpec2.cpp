#include "test_logic_config.h"
#include "board_id/boards_id.h"
#include "board_id/boards_dictionary.h"

/**
 * Chrysler/Continental GPEC2 (NXP MPC5566), rusefi-gpec2 firmware.
 *
 * outputNames must stay in the same order as the ECU's OUTPUTS[] in
 * rusefi-gpec2 firmware/hardware/board_hw_test.cpp
 * The ECU reports 17 low sides followed by generator field and purge high sides.
 * Injectors and relays use STIM pads 1..11. Pad discovery confirmed
 * coils on pads 12..17. Generator field and purge use pads 18 and 19.
 * DC 0 is the throttle H-bridge: its two motor terminals (C2-3, C2-4)
 * go to the last two digital pads, as on every other board with a DC output.
 */
BoardConfig makeGpec2BoardConfig() {
	return {
		.boardName = "gpec2",
		// the board's own defaults already route PPS, CLT and IAT
		.desiredEngineConfig = -1,
		.boardIds = { STATIC_BOARD_ID_GPEC2, 0 },
		.channels = {
			// Official STIM TPS pads. GPEC2 follows the standard divider ranges;
			// GPEC2A's elevated primary range compensates its different input bias.
			// These are QC expectations, not ADC calibration or channel remapping.
			{ "TPS1_1", PULLED_DOWN_RANGE_ANALOG(DOWN_7B, UP_7B, 680'000) }, // STIM7B
			// The live GPEC2 value is a stable raw byte 45 (0.882353 V). The
			// generic +7.5% ceiling is 0.881039 V, which falls between raw bytes
			// 44 and 45, so it rejects the correct quantized value by 1.3 mV.
			// Extend only this upper edge to +8%; raw 45 passes while raw 46
			// (0.901961 V) still fails.
			{ "TPS1_2", 1.0f,
				ANALOG_L * PULLED_DOWN_VOLTAGE(DOWN_9B, UP_9B, 680'000),
				1.08f * PULLED_DOWN_VOLTAGE(DOWN_9B, UP_9B, 680'000) }, // STIM9B
			// PPS reaches the eQADC with no extra divider
			// (analogInputDividerCoefficient = 1). The GPEC2 input pull network is
			// not documented, so these ranges assume the usual high-impedance input
			// on the standard stim pads. UNVERIFIED on the rig: adjust once measured.
			{ "PPS1", PULLED_DOWN_RANGE(DOWN_10B, UP_10B, 680'000) },
			{ "PPS2", PULLED_DOWN_RANGE(DOWN_11B, UP_11B, 680'000) },
			// MAP now wired: standard high-impedance pressure input on the
			// stim 8B pads, same config as the harley/nissan MAP channel.
			{ "MAP", PULLED_DOWN_RANGE(DOWN_8B, UP_8B, 680'000) },
			// CLT (via stim pin 6) and IAT are wired and confirmed on
			// their fixture pads on 2026-11-24 (pulling stim pin 6 railed CLT).
			// The CLT_VALUE/IAT_VALUE theoretical math does NOT apply here: its
			// pull-up (5230/2000) and stim-load (2000/1000) constants were
			// inherited from GPEC2A and do not match this GPEC2 rig's resistors.
			// The raw divider voltages are stable, so ranges are calibrated to the
			// measured values (+/-7.5% ANALOG band). Temperature *accuracy* still
			// needs the true physical pull-up (resistance-substitution test) set
			// as bias_resistor in board_configuration.cpp.
			{ "CLT", 1.0f, 1.765f * ANALOG_L, 1.765f * ANALOG_H }, // C2-12, stim pin 6, measured 1.765 V
			{ "IAT", 1.0f, 1.000f * ANALOG_L, 1.000f * ANALOG_H }, // C2-17, measured 1.000 V
			{ nullptr, 0, 0, 0 }, // BATT: not part of this QC configuration

			{ nullptr, 0, 0, 0 }, // TPS2_1: single throttle on this board
			{ nullptr, 0, 0, 0 }, // TPS2_2
			{ nullptr, 0, 0, 0 }, // AUXL1
			{ nullptr, 0, 0, 0 }, // AUXL2
				// RAW_ANALOG_2 index 4: oil pressure (C2-20) on stim pad 12B.
				// UNVERIFIED on the rig: range assumes the standard divider.
				{ "OIL_PRESSURE", PULLED_DOWN_RANGE_ANALOG(DOWN_12B, UP_12B, 680'000) },
				{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 5, unused
				{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 6, unused
				{ nullptr, 0, 0, 0 }, // RAW_ANALOG_2 index 7, unused
				// RAW_LUA_ANALOG_1 index 0: upstream O2 bank 1 (C2-44) on stim pad 13B.
				{ "O2_1_UPSTREAM", PULLED_DOWN_RANGE_ANALOG(DOWN_13B, UP_13B, 680'000) },
				// RAW_LUA_ANALOG_1 index 1: upstream O2 bank 2 (C2-41) on stim pad 14B.
				{ "O2_2_UPSTREAM", PULLED_DOWN_RANGE_ANALOG(DOWN_14B, UP_14B, 680'000) },
		},
		// CKP C2-86 plus cams C2-85/62/63/61; firmware must enable all five.
		.eventExpected = {/*crank*/true, false, /*cam1*/true, /*cam2*/true, /*cam3*/true, /*cam4*/true, /*vss*/false},
		.buttonExpected = {false, false, false},
		.auxDigitalExpected = {false, false, false, false,
		false, false, false, false},
		// Names follow ECU ordinals, which match STIM pad order directly.
		.outputNames = {
 "Injector 1",
 "Injector 2",
 "C2-10 Injector 3",
 "C2-11 Injector 4",
 "C2-79 Injector 5",
 "C2-80 Injector 6",
 "C1-78 Fan",
 "C1-79 A/C",
 "C1-80 ASD",
 "C1-81 Starter",
 "C1-84 Fuel pump",
 "C2-1 Coil 1",
 "C2-25 Coil 2",
 "C2-49 Coil 3",
 "C2-73 Coil 4",
 "C2-74 Coil 5",
 "C2-75 Coil 6",
 "C2-2 Generator field",
 "C1-94 Purge high side",
		},
		.wboUnitsCount = 0,
		// Retain the previously qualified DC fixture offset; revalidate on this harness.
		.dcHackValue = 1,
		.highSideStartingIndex = 0, .wboStartIndex = 0,
		// Check ECU metadata even though no output pad remapping is needed.
		.outputTestLineMapCount = 19,
		.outputTestLowSideCount = 17,
	};
}
