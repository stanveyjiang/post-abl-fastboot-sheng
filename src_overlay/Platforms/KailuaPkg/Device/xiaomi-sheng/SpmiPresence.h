#pragma once

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>

// Snapshot the protocol database only. Never call the returned interface.
STATIC EFI_STATUS
QuerySpmiPresence (IN EFI_SYSTEM_TABLE *SystemTable)
{
  STATIC EFI_GUID SpmiGuid = {
    0xfa5f306b, 0xf47d, 0x4ac4, { 0xa4, 0x7d, 0x88, 0x2f, 0x82, 0x04, 0xec, 0x30 }
  };
  VOID *Interface = NULL;

  return SystemTable->BootServices->LocateProtocol (&SpmiGuid, NULL, &Interface);
}
