#!/usr/bin/env python3
"""Generate a probe-only DXE Core Image.c from the pinned BaseCore source."""

import hashlib
import sys
from pathlib import Path

IMAGE_SHA256 = "3cf8da95004c36cf741a65b00095e1396116cc4f01ef9b7afb5dea63f1d77580"

HELPER = """// Non-NULL only during CoreExit following a normal SPMI return.
STATIC LOADED_IMAGE_PRIVATE_DATA *mShengReturnedImage;

STATIC UINTN
ShengProbeImageKind (IN CONST EFI_DEVICE_PATH_PROTOCOL *Path)
{
  STATIC CONST EFI_GUID Control = {
    0x5988f617, 0x7876, 0x445d, { 0xbd, 0x31, 0x59, 0x0b, 0x8e, 0x4e, 0x2b, 0x6c }
  };
  STATIC CONST EFI_GUID Spmi = {
    0x2a7b4bef, 0x80cd, 0x49e1, { 0xb4, 0x73, 0x37, 0x4b, 0xa4, 0xd6, 0x73, 0xfc }
  };
  CONST MEDIA_FW_VOL_FILEPATH_DEVICE_PATH *File;

  for (; (Path != NULL) && !IsDevicePathEnd (Path); Path = NextDevicePathNode (Path)) {
    if (DevicePathNodeLength (Path) < sizeof (*Path)) {
      break;
    }
    if ((DevicePathType (Path) == MEDIA_DEVICE_PATH) &&
        (DevicePathSubType (Path) == MEDIA_PIWG_FW_FILE_DP) &&
        (DevicePathNodeLength (Path) == sizeof (*File))) {
      File = (CONST MEDIA_FW_VOL_FILEPATH_DEVICE_PATH *)Path;
      if (CompareMem (&File->FvFileName, &Control, sizeof (Control)) == 0) {
        return 1;
      }
      if (CompareMem (&File->FvFileName, &Spmi, sizeof (Spmi)) == 0) {
        return 2;
      }
    }
  }
  return 0;
}

"""

ENTRY = "    Image->Status  = Image->EntryPoint (ImageHandle, Image->Info.SystemTable);"
TRACE = """    UINTN ShengImageKind = ShengProbeImageKind (Image->Info.FilePath);
    if (ShengImageKind == 1) {
      DEBUG ((DEBUG_WARN, "SHENG_V14_CONTROL_ENTRY_4S\\n"));
      CoreStall (4000000);
    } else if (ShengImageKind == 2) {
      DEBUG ((DEBUG_WARN, "SHENG_V14_SPMI_CALL_6S\\n"));
      CoreStall (6000000);
    }
""" + ENTRY + """
    if (ShengImageKind == 2) {
      DEBUG ((DEBUG_WARN, "SHENG_V14_SPMI_RETURN_8S: %r\\n", Image->Status));
      CoreStall (8000000);
      mShengReturnedImage = Image;
    }
"""

CALL_EXIT = "    CoreExit (ImageHandle, Image->Status, 0, NULL);"
EXIT_JUMP = """  CoreRestoreTpl (OldTpl);
  //
  // return to StartImage
  //
  LongJump (Image->JumpContext, (UINTN)-1);"""
TRACE_EXIT = """  BOOLEAN ShengDirectExit = FALSE;
  if (Image == mShengReturnedImage) {
    mShengReturnedImage = NULL;
  } else if (ShengProbeImageKind (Image->Info.FilePath) == 2) {
    ShengDirectExit = TRUE;
  }
  CoreRestoreTpl (OldTpl);
  // CoreExit accepted the current, started image and handled ExitData.
  // Stall after restoring the caller's TPL, before the nonlocal return.
  if (ShengDirectExit) {
    DEBUG ((DEBUG_WARN, "SHENG_V14_SPMI_DIRECT_EXIT_12S: %r\\n", Status));
    CoreStall (12000000);
  }
  //
  // return to StartImage
  //
  LongJump (Image->JumpContext, (UINTN)-1);"""


def generate(source: bytes) -> str:
    source = source.replace(b"\r\n", b"\n")
    if hashlib.sha256(source).hexdigest() != IMAGE_SHA256:
        raise ValueError("Unexpected BaseCore Image.c; refusing to instrument")
    text = source.decode("utf-8")
    # Place the helper before the documented CoreStartImage definition.
    definition = "EFI_STATUS\nEFIAPI\nCoreStartImage ("
    if any(text.count(anchor) != 1 for anchor in (definition, ENTRY, CALL_EXIT, EXIT_JUMP)):
        raise ValueError("DXE Core entry or exit anchors changed")
    comment = text.rindex("/**", 0, text.index(definition))
    text = text[:comment] + HELPER + text[comment:]
    return (text.replace(ENTRY, TRACE.rstrip("\n"))
            .replace(CALL_EXIT, CALL_EXIT + "\n    // CoreExit can return only on failure.\n"
                     "    if (Image == mShengReturnedImage) {\n      mShengReturnedImage = NULL;\n    }")
            .replace(EXIT_JUMP, TRACE_EXIT))


if __name__ == "__main__":
    src, dst = map(Path, sys.argv[1:])
    dst.write_text(generate(src.read_bytes()), encoding="utf-8", newline="\n")
