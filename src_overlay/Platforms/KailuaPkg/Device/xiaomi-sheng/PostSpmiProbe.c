#include "SpmiPresence.h"

EFI_STATUS EFIAPI
DxeCheckpointEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;
  UINTN      DelaySeconds;

  Status = QuerySpmiPresence (SystemTable);
  // Timing is a fallback when the screen debug console is not visible.
  if (Status == EFI_SUCCESS) {
    DelaySeconds = 8;
  } else if (Status == EFI_NOT_FOUND) {
    DelaySeconds = 4;
  } else {
    DelaySeconds = 12;
  }

  DEBUG ((DEBUG_WARN, "SHENG_V12_PostSpmiProbe LocateProtocol=%r delay=%u s\n",
          Status, (UINT32)DelaySeconds));
  MicroSecondDelay (DelaySeconds * 1000000);
  return EFI_SUCCESS;
}
