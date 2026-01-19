#include <windows.h>
#include <format>
#include <fstream>

#include "nya_commonhooklib.h"
#include "nfsmw.h"
#include "chloemenulib.h"

enum eCareerBin {
	BIN_RAZOR = 1,
	BIN_BULL,
	BIN_RONNIE,
	BIN_JV,
	BIN_WEBSTER,
	BIN_MING,
	BIN_KAZE,
	BIN_JEWELS,
	BIN_EARL,
	BIN_BARON,
	BIN_BIGLOU,
	BIN_IZZY,
	BIN_VIC,
	BIN_TAZ,
	BIN_SONNY,
	BIN_ROG,
};

void WriteLog(const std::string& str) {
	static auto file = std::ofstream("NFSMWPerformanceScaling_gcp.log");

	file << str;
	file << "\n";
	file.flush();
}

bool IsInRace(const char* raceName) {
	if (!GRaceStatus::fObj) return false;
	if (!GRaceStatus::fObj->mRaceParms) return false;

	auto name = GRaceParameters::GetEventID(GRaceStatus::fObj->mRaceParms);
	if (name && !strcmp(name, raceName)) return true;
	return false;
}

bool bReturnRealPerformance  = false;
bool bReturnPresetPerformance  = false;
void OnPerfCandidateSearch() {
	bReturnPresetPerformance = true;
}

uintptr_t PerformanceCandidatesHookedASM_jmp = 0x60D580;
void __attribute__((naked)) PerformanceCandidatesHookedASM() {
	__asm__ (
		"pushad\n\t"
		"call %1\n\t"
		"popad\n\t"
		"jmp %0\n\t"
			:
			:  "m" (PerformanceCandidatesHookedASM_jmp), "i" (OnPerfCandidateSearch)
	);
}

float __thiscall GetCatchupCheatHooked(ICheater* pThis) {
	return 0;
}

// sonny:
// 0.4 was competitive for the sprint race

ISimable* pPlayerCar = nullptr;

bool bOverrideAIPerformance = false;
float fOverrideAITopSpeed = 0.0;
float fOverrideAIAcceleration = 0.0;
float fOverrideAIHandling = 0.0;

bool bOverrideAICarSelectPerformance = false;
float fOverrideAICarSelectTopSpeed = 0.0;
float fOverrideAICarSelectAcceleration = 0.0;
float fOverrideAICarSelectHandling = 0.0;

bool bSetDriveSpeed = true;

void DoAIPerformanceMatching(Physics::Info::Performance* vehicle) {
	if (!vehicle) return;

	if (bOverrideAIPerformance) {
		vehicle->TopSpeed = fOverrideAITopSpeed;
		vehicle->Acceleration = fOverrideAIAcceleration;
		vehicle->Handling = fOverrideAIHandling;
		WriteLog(std::format("performance matching custom {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
		return;
	}

	if (!GRaceStatus::fObj || GRaceStatus::fObj->mRaceContext != kRaceContext_Career) {
		bReturnRealPerformance = true;
		pPlayerCar->mCOMObject->Find<IVehicle>()->GetPerformance(vehicle);
		WriteLog(std::format("performance matching player {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
		return;
	}

	switch (FEDatabase->mUserProfile->TheCareerSettings.CurrentBin) {
		case BIN_RAZOR:
		case BIN_BULL:
		case BIN_RONNIE:
		case BIN_JV:
		case BIN_WEBSTER:
		case BIN_MING:
		case BIN_KAZE:
		case BIN_JEWELS:
			vehicle->Acceleration = 2.0;
			vehicle->Handling = 2.0;
			vehicle->TopSpeed = 2.0;
			break;
		case BIN_EARL:
		case BIN_BARON:
		case BIN_BIGLOU:
		case BIN_IZZY:
		case BIN_VIC:
		case BIN_ROG: // prologue
		default:
			vehicle->Acceleration = 1.0;
			vehicle->Handling = 1.0;
			vehicle->TopSpeed = 1.0;
			break;
		case BIN_TAZ:
			// taz races
			if (IsInRace("14.2.4") || IsInRace("15.2.1.r")) {
				vehicle->Acceleration = 0.9;
				vehicle->Handling = 0.9;
				vehicle->TopSpeed = 0.9;
			}
			else {
				vehicle->Acceleration = 0.7;
				vehicle->Handling = 0.7;
				vehicle->TopSpeed = 0.7;
			}
			break;
		case BIN_SONNY:
			// sonny race 2
			if (IsInRace("15.1.1.r")) {
				// i beat this on 0.4 but it was due to sonny hitting a traffic car
				vehicle->Acceleration = 0.35;
				vehicle->Handling = 0.35;
				vehicle->TopSpeed = 0.35;
			}
			else {
				vehicle->Acceleration = 0.5;
				vehicle->Handling = 0.5;
				vehicle->TopSpeed = 0.5;
			}
			break;
	}
	WriteLog(std::format("performance matching career bin {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
}

void DoAIPerformanceMatchingForCarSelect(Physics::Info::Performance* vehicle) {
	if (!vehicle) return;

	if (bOverrideAICarSelectPerformance) {
		vehicle->TopSpeed = fOverrideAICarSelectTopSpeed;
		vehicle->Acceleration = fOverrideAICarSelectAcceleration;
		vehicle->Handling = fOverrideAICarSelectHandling;
		WriteLog(std::format("performance matching custom {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
		return;
	}

	if (!GRaceStatus::fObj || GRaceStatus::fObj->mRaceContext != kRaceContext_Career) {
		bReturnRealPerformance = true;
		pPlayerCar->mCOMObject->Find<IVehicle>()->GetPerformance(vehicle);
		WriteLog(std::format("performance matching player {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
		return;
	}

	switch (FEDatabase->mUserProfile->TheCareerSettings.CurrentBin) {
		case BIN_RAZOR:
		case BIN_BULL:
		case BIN_RONNIE:
		default:
			vehicle->Acceleration = 2.0;
			vehicle->Handling = 2.0;
			vehicle->TopSpeed = 2.0;
			break;
		case BIN_JV:
		case BIN_WEBSTER:
			vehicle->Acceleration = 0.8;
			vehicle->Handling = 0.8;
			vehicle->TopSpeed = 0.8;
		case BIN_MING:
		case BIN_KAZE:
		case BIN_JEWELS:
			vehicle->Acceleration = 0.6;
			vehicle->Handling = 0.6;
			vehicle->TopSpeed = 0.6;
		case BIN_EARL:
		case BIN_BARON:
		case BIN_BIGLOU:
			vehicle->Acceleration = 0.4;
			vehicle->Handling = 0.4;
			vehicle->TopSpeed = 0.4;
		case BIN_IZZY:
		case BIN_VIC:
		case BIN_TAZ:
			vehicle->Acceleration = 0.3;
			vehicle->Handling = 0.3;
			vehicle->TopSpeed = 0.3;
			break;
		case BIN_SONNY:
		case BIN_ROG:
			vehicle->Acceleration = 0.0;
			vehicle->Handling = 0.0;
			vehicle->TopSpeed = 0.0;
			break;
	}
	WriteLog(std::format("performance matching career bin {:.2f} {:.2f} {:.2f}", vehicle->TopSpeed, vehicle->Acceleration, vehicle->Handling));
}

bool __thiscall GetPerformanceHooked(uint32_t pThis, Physics::Info::Performance* out) {
	if (bReturnRealPerformance) {
		bReturnRealPerformance = false;
		out->TopSpeed = *(float*)(pThis + 0xEC);
		out->Handling = *(float*)(pThis + 0xF0);
		out->Acceleration = *(float*)(pThis + 0xF4);
		return *(bool*)(pThis + 0xF8);
	}
	else if (bReturnPresetPerformance) {
		bReturnPresetPerformance = false;
		DoAIPerformanceMatchingForCarSelect(out);
		return true;
	}
	else {
		out->Acceleration = 1.0;
		out->Handling = 1.0;
		out->TopSpeed = 1.0;
	}
	return true;
}

float __thiscall GetTopSpeedHooked(IVehicle* pThis) {
	return 1000;
}

float __thiscall GetAccelerationHooked(IVehicle* pThis, float a2) {
	return 1000;
}

ISimable* VehicleConstructHooked(Sim::Param params) {
	auto vehicle = (VehicleParams*)params.mData;
	if (vehicle->carClass == DRIVER_RACER) {
		DoAIPerformanceMatching(vehicle->matched);
	}
	auto veh = PVehicle::Construct(params);
	if (veh && vehicle->carClass == DRIVER_HUMAN) {
		pPlayerCar = veh;
	}
	return veh;
}

void ValueEditorMenu(float& value) {
	ChloeMenuLib::BeginMenu();

	static char inputString[1024] = {};
	ChloeMenuLib::AddTextInputToString(inputString, 1024, true);
	ChloeMenuLib::SetEnterHint("Apply");

	if (DrawMenuOption(inputString + (std::string)"...", "", false, false) && inputString[0]) {
		value = std::stof(inputString);
		memset(inputString,0,sizeof(inputString));
		ChloeMenuLib::BackOut();
	}

	ChloeMenuLib::EndMenu();
}

void ValueEditorMenu(int& value) {
	ChloeMenuLib::BeginMenu();

	static char inputString[1024] = {};
	ChloeMenuLib::AddTextInputToString(inputString, 1024, true);
	ChloeMenuLib::SetEnterHint("Apply");

	if (DrawMenuOption(inputString + (std::string)"...", "", false, false) && inputString[0]) {
		value = std::stoi(inputString);
		memset(inputString,0,sizeof(inputString));
		ChloeMenuLib::BackOut();
	}

	ChloeMenuLib::EndMenu();
}

void QuickValueEditor(const char* name, float& value) {
	if (DrawMenuOption(std::format("{} - {}", name, value))) { ValueEditorMenu(value); }
}

void QuickValueEditor(const char* name, int& value) {
	if (DrawMenuOption(std::format("{} - {}", name, value))) { ValueEditorMenu(value); }
}

void QuickValueEditor(const char* name, bool& value) {
	if (DrawMenuOption(std::format("{} - {}", name, value))) { value = !value; }
}

void PerformanceScalingMenu() {
	ChloeMenuLib::BeginMenu();

	QuickValueEditor("Override AI Drive Speed", bSetDriveSpeed);
	QuickValueEditor("Override AI Performance", bOverrideAIPerformance);

	static float f = 0.0;
	float tmp = f;
	QuickValueEditor("All Stats", f);
	if (f != tmp) {
		bOverrideAIPerformance = true;
		fOverrideAITopSpeed = f;
		fOverrideAIAcceleration = f;
		fOverrideAIHandling = f;
	}
	QuickValueEditor("Top Speed", fOverrideAITopSpeed);
	QuickValueEditor("Acceleration", fOverrideAIAcceleration);
	QuickValueEditor("Handling", fOverrideAIHandling);

	QuickValueEditor("Override AI Car Choice Performance", bOverrideAICarSelectPerformance);

	static float f2 = 0.0;
	tmp = f2;
	QuickValueEditor("All Stats", f2);
	if (f2 != tmp) {
		bOverrideAICarSelectPerformance = true;
		fOverrideAICarSelectTopSpeed = f2;
		fOverrideAICarSelectAcceleration = f2;
		fOverrideAICarSelectHandling = f2;
	}
	QuickValueEditor("Top Speed", fOverrideAICarSelectTopSpeed);
	QuickValueEditor("Acceleration", fOverrideAICarSelectAcceleration);
	QuickValueEditor("Handling", fOverrideAICarSelectHandling);

	//QuickValueEditor("Player Bounty", FEDatabase->mUserProfile->PlayersCarStable.SoldHistoryBounty);
	//QuickValueEditor("Player Cash", FEDatabase->mUserProfile->TheCareerSettings.CurrentCash);
	//int bin = FEDatabase->mUserProfile->TheCareerSettings.CurrentBin;
	//QuickValueEditor("CurrentBin", bin);
	//FEDatabase->mUserProfile->TheCareerSettings.CurrentBin = bin;
	//QuickValueEditor("UnlockAllThings", UnlockAllThings);

	auto status = GRaceStatus::fObj;
	if (status && status->mRaceParms) {
		DrawMenuOption(std::format("Race - {}", GRaceParameters::GetEventID(status->mRaceParms)));
	}

	ChloeMenuLib::EndMenu();
}

void MainLoop() {
	if (!bSetDriveSpeed) return;

	auto cars = VEHICLE_LIST::GetList(VEHICLE_AIRACERS);
	for (int i = 0; i < cars.size(); i++) {
		auto car = cars[i];
		car->mCOMObject->Find<IVehicleAI>()->SetDriveSpeed(500);
	}
}

float __thiscall GetShortcutSkillHooked(AIVehicle* pThis) {
	return 1.0;
}

BOOL WINAPI DllMain(HINSTANCE, DWORD fdwReason, LPVOID) {
	switch( fdwReason ) {
		case DLL_PROCESS_ATTACH: {
			if (NyaHookLib::GetEntryPoint() != 0x3C4040) {
				MessageBoxA(nullptr, "Unsupported game version! Make sure you're using v1.3 (.exe size of 6029312 bytes)", "nya?!~", MB_ICONERROR);
				return TRUE;
			}

			NyaHooks::PlaceWorldServiceHook();
			NyaHooks::aWorldServiceFuncs.push_back(MainLoop);
			NyaHooks::PlaceLateInitHook();
			NyaHooks::aLateInitFuncs.push_back([]() { *(void**)0x92C534 = (void*)&VehicleConstructHooked; });

			NyaHookLib::PatchRelative(NyaHookLib::JMP, 0x4333F0, &GetShortcutSkillHooked);
			NyaHookLib::PatchRelative(NyaHookLib::CALL, 0x61DDE3, &PerformanceCandidatesHookedASM);
			NyaHookLib::Patch(0x8925C8, &GetCatchupCheatHooked);
			NyaHookLib::Patch(0x8AA8FC, &GetPerformanceHooked);
			NyaHookLib::Patch(0x892A64, &GetTopSpeedHooked);
			NyaHookLib::Patch(0x892A68, &GetAccelerationHooked);

			// use SuspensionRacer instead of SuspensionSimple for racers - fixes popped tire behavior and changes rubberbanding
			//NyaHookLib::Patch(0x6380CB + 1, "SuspensionRacer");
			//NyaHookLib::Patch(0x67F353 + 1, "SuspensionRacer");

			ChloeMenuLib::RegisterMenu("Performance Scaling", &PerformanceScalingMenu);

			WriteLog("Mod initialized");
		} break;
		default:
			break;
	}
	return TRUE;
}