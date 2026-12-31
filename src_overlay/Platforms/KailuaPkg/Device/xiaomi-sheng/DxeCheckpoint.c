#include <Uefi.h>
#include <Protocol/LoadedImage.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/DevicePathLib.h>
#include <Library/TimerLib.h>

// FV file GUIDs, not protocol GUIDs. Observe only; never start an image here.
STATIC CONST EFI_GUID mControl = {
  0x5988f617, 0x7876, 0x445d, { 0xbd, 0x31, 0x59, 0x0b, 0x8e, 0x4e, 0x2b, 0x6c }
};
STATIC CONST EFI_GUID mSpmi = {
  0x2a7b4bef, 0x80cd, 0x49e1, { 0xb4, 0x73, 0x37, 0x4b, 0xa4, 0xd6, 0x73, 0xfc }
};
STATIC CONST EFI_GUID mStop = {
  0x733438ba, 0x10f6, 0x4355, { 0x8b, 0x00, 0xab, 0xec, 0xae, 0x4e, 0x35, 0x97 }
};
STATIC VOID    *mRegistration;
STATIC BOOLEAN mControlSeen;

STATIC VOID EFIAPI
OnImageLoad (IN EFI_EVENT Event, IN VOID *Context)
{
  EFI_BOOT_SERVICES             *Boot;
  EFI_LOADED_IMAGE_PROTOCOL     *Image;
  EFI_DEVICE_PATH_PROTOCOL      *Node;
  MEDIA_FW_VOL_FILEPATH_DEVICE_PATH *File;
  EFI_HANDLE                    Handle;
  UINTN                         Size;

  Boot = Context;
  for (;;) {
    Size = sizeof (Handle);
    if (EFI_ERROR (Boot->LocateHandle (ByRegisterNotify, NULL, mRegistration, &Size, &Handle))) {
      return;
    }
    if (EFI_ERROR (Boot->HandleProtocol (Handle, &gEfiLoadedImageProtocolGuid, (VOID **)&Image)) ||
        (Image == NULL) || (Image->FilePath == NULL)) {
      continue;
    }
    for (Node = Image->FilePath; !IsDevicePathEnd (Node); Node = NextDevicePathNode (Node)) {
      if (DevicePathNodeLength (Node) < sizeof (*Node)) {
        break;
      }
      if ((DevicePathType (Node) != MEDIA_DEVICE_PATH) ||
          (DevicePathSubType (Node) != MEDIA_PIWG_FW_FILE_DP) ||
          (DevicePathNodeLength (Node) != sizeof (*File))) {
        continue;
      }
      File = (MEDIA_FW_VOL_FILEPATH_DEVICE_PATH *)Node;
      if (!mControlSeen && (CompareMem (&File->FvFileName, &mControl, sizeof (EFI_GUID)) == 0)) {
        mControlSeen = TRUE;
        DEBUG ((DEBUG_WARN, "SHENG_V12_CONTROL_LOAD_4S\n"));
        MicroSecondDelay (4000000);
      } else if (CompareMem (&File->FvFileName, &mSpmi, sizeof (EFI_GUID)) == 0) {
        Boot->CloseEvent (Event);
        if (mControlSeen) {
          DEBUG ((DEBUG_WARN, "SHENG_V12_SPMI_LOAD_6S\n"));
          MicroSecondDelay (6000000);
        }
        return;
      } else if (CompareMem (&File->FvFileName, &mStop, sizeof (EFI_GUID)) == 0) {
        Boot->CloseEvent (Event);
        return;
      }
    }
  }
}

EFI_STATUS EFIAPI
DxeCheckpointEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
  EFI_BOOT_SERVICES *Boot;
  EFI_EVENT         Event;
  EFI_STATUS        Status;

  Boot = SystemTable->BootServices;
  Status = Boot->CreateEvent (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, OnImageLoad, Boot, &Event);
  if (!EFI_ERROR (Status)) {
    Status = Boot->RegisterProtocolNotify (&gEfiLoadedImageProtocolGuid, Event, &mRegistration);
    if (EFI_ERROR (Status)) {
      Boot->CloseEvent (Event);
    }
  }
  DEBUG ((DEBUG_WARN, "SHENG_V12_PostScmProbe notify=%r\n", Status));
  return EFI_SUCCESS;
}
