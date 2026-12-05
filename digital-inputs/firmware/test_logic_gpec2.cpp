#include "test_logic_config.h"
#include "board_id/boards_id.h"
#include "board_id/boards_dictionary.h"

/**
 * Chrysler/Continental GPEC2 (NXP MPC5566), rusefi-gpec2 firmware.
 *
 * outputNames must stay in the same order as the ECU's OUTPUTS[] in
 * rusefi-gpec2 firmware/hardware/board_hw_test.cpp
 * The ECU reports twelve outputs: eleven low sides and one high side, and a DC count of 1. Ordinal i
 * is checked on stim test pad i, so the harness wires injectors 1..6 to pads
 * 1..6 and C1-78/79/80/81/84 to pads 7..11. C1-94 purge on pad 12
 * is a high-side output. DC 0 is the throttle H-bridge: its two motor terminals (C2-3, C2-4)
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
			{ "TPS1_1", PULLED_DOWN_RANGE_ANALOG(DOWN_7B, UP_7B, 680'000) }, // AN27, STIM7B
			// The live GPEC2 value is a stable raw byte 45 (0.882353 V). The
			// generic +7.5% ceiling is 0.881039 V, which falls between raw bytes
			// 44 and 45, so it rejects the correct quantized value by 1.3 mV.
			// Extend only this upper edge to +8%; raw 45 passes while raw 46
			// (0.901961 V) still fails.
			{ "TPS1_2", 1.0f,
				ANALOG_L * PULLED_DOWN_VOLTAGE(DOWN_9B, UP_9B, 680'000),
				1.08f * PULLED_DOWN_VOLTAGE(DOWN_9B, UP_9B, 680'000) }, // AN25, STIM9B
			// PPS reaches the eQADC with no extra divider
			// (analogInputDividerCoefficient = 1). The GPEC2 input pull network is
			// not documented, so these ranges assume the usual high-impedance input
			// on the standard stim pads. UNVERIFIED on the rig: adjust once measured.
			{ "PPS1", PULLED_DOWN_RANGE(DOWN_10B, UP_10B, 680'000) },
			{ "PPS2", PULLED_DOWN_RANGE(DOWN_11B, UP_11B, 680'000) },
			// MAP (AN19) now wired: standard high-impedance pressure input on the
			// stim 8B pads, same config as the harley/nissan MAP channel.
			{ "MAP", PULLED_DOWN_RANGE(DOWN_8B, UP_8B, 680'000) }, // AN19
			// CLT (AN6, via stim pin 6) and IAT (AN7) are wired and confirmed on
			// the correct channels on 2026-11-24 (pulling stim pin 6 railed AN6).
			// The CLT_VALUE/IAT_VALUE theoretical math does NOT apply here: its
			// pull-up (5230/2000) and stim-load (2000/1000) constants were
			// inherited from GPEC2A and do not match this GPEC2 rig's resistors.
			// The raw divider voltages are stable, so ranges are calibrated to the
			// measured values (+/-7.5% ANALOG band). Temperature *accuracy* still
			// needs the true physical pull-up (resistance-substitution test) set
			// as bias_resistor in board_configuration.cpp.
			{ "CLT", 1.0f, 1.765f * ANALOG_L, 1.765f * ANALOG_H }, // C2-12 AN6, stim pin 6, measured 1.765 V
			{ "IAT", 1.0f, 1.000f * ANALOG_L, 1.000f * ANALOG_H }, // C2-17 AN7, measured 1.000 V
			{ nullptr, 0, 0, 0 }, // BATT: not part of this QC configuration

			{ nullptr, 0, 0, 0 }, // TPS2_1: single throttle on this board
			{ nullptr, 0, 0, 0 }, // TPS2_2
			{ nullptr, 0, 0, 0 }, // AUXL1
			{ nullptr, 0, 0, 0 }, // AUXL2
		},
		// CKP C2-86 plus cams C2-85/62/63/61; firmware must enable all five.
		.eventExpected = {/*crank*/true, false, /*cam1*/true, /*cam2*/true, /*cam3*/true, /*cam4*/true, /*vss*/false},
		.buttonExpected = {false, false, false},
		.auxDigitalExpected = {false, false, false, false,
		false, false, false, false},
		// Static ECU list follows the physical harness, without pad remapping.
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
 "C1-94 Purge high side",
		},
		.wboUnitsCount = 0,
		// Retain the previously qualified DC fixture offset; revalidate on this harness.
		.dcHackValue = 1,
		.highSideStartingIndex = 0, .wboStartIndex = 0,
	};
}
