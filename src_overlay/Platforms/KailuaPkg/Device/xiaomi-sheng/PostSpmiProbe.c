#include "SpmiPresence.h"

EFI_STATUS EFIAPI
DxeCheckpointEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_STATUS Status;

  Status = QuerySpmiPresence (SystemTable);
  DEBUG ((DEBUG_WARN, "SHENG_V14_PostSpmiProbe LocateProtocol=%r\n", Status));
  return EFI_SUCCESS;
}
