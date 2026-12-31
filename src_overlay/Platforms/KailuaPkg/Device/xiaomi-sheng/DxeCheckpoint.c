#include <Uefi.h>
#include <Library/DebugLib.h>

EFI_STATUS EFIAPI
DxeCheckpointEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  DEBUG ((DEBUG_WARN, "SHENG_V13_PostScmProbe\n"));
  return EFI_SUCCESS;
}
