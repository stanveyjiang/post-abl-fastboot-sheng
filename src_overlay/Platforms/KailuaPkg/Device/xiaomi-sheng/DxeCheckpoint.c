#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>

EFI_STATUS EFIAPI
DxeCheckpointEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  DEBUG ((DEBUG_WARN, "SHENG_DXE_CHECKPOINT_4S\n"));
  MicroSecondDelay (4000000);
  return EFI_SUCCESS;
}
