#include "memory.h"
#include <tlhelp32.h>
namespace memory {
	HWND windowHandle = nullptr;
	HANDLE processHandle = nullptr;
	DWORD processID = 0;
	uintptr_t matchmakingBase = 0;
	uintptr_t moduleBase = 0;

	//attach to our process
	bool attachToProcess() {
		//We will use the window handle find the processID
		windowHandle = FindWindowW(nullptr, L"Counter-Strike 2");
		if(windowHandle) GetWindowThreadProcessId(windowHandle, &processID);
		//We need a process handle to read memory from the process
		processHandle = OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, processID);
		if (processHandle == nullptr) return false;
		//We need this for maps
		matchmakingBase = getModuleBase(L"matchmaking.dll");
		//All of our game info is found in client.dll. We need the base address of that to perform our memory reads
		moduleBase = getModuleBase(L"client.dll");

		return true;
	}

	//Find the module base of the given process/module - I used an example from Stack Overflow.
	uintptr_t getModuleBase(const wchar_t* moduleName) {
		//Take a snapshot of all modules (dll's or exe's) loaded in the target process
		HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32,GetProcessId(processHandle));
		MODULEENTRY32W entry{};
		entry.dwSize = sizeof(entry);
		uintptr_t base = 0;
		//Walk the module list until the name matches and take the base address
		if (Module32FirstW(snapshot, &entry)) {
			do {
				if (lstrcmpiW(entry.szModule, moduleName) == 0) {
					base = reinterpret_cast<uintptr_t>(entry.modBaseAddr);
					break;
				}
			} while (Module32NextW(snapshot, &entry));
		}

		CloseHandle(snapshot);
		return base;
	}

	//Memory Reading function
	//This version reads directly in to our buffer
	uint64_t memRead(uintptr_t address, void* buffer, size_t size) {
		SIZE_T bytesRead = 0;
		ReadProcessMemory(processHandle, reinterpret_cast<LPCVOID>(address), buffer, size, &bytesRead);
		return bytesRead;
	}
}