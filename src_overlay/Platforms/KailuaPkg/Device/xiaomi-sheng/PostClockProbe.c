#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>

EFI_STATUS EFIAPI
PostClockProbeEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  DEBUG ((DEBUG_WARN, "SHENG_POST_CLOCK_7S\n"));
  MicroSecondDelay (7000000);
  return EFI_SUCCESS;
}
