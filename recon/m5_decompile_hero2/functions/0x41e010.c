// rea decompile_all
// name: FUN_0041e010
// address: 0x41e010
// body: available
// range: 0x41e010-0x41ebaa inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined2 FUN_0041e010(void)

{
  float fVar1;
  float fVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  float unaff_EBX;
  float *pfVar6;
  int unaff_EDI;
  float10 fVar7;
  float10 fVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  int iStack_28;
  float local_24;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  undefined4 local_c;
  float local_8;
  
  if ((*(int *)(unaff_EDI + 0xef4) == 0) ||
     (*(short *)(*(int *)(*(int *)(unaff_EDI + 0xef4) + 0x2c) + 4) != 0x455)) {
    return 0;
  }
  cVar3 = FUN_0041da50();
  if (cVar3 != '\0') {
    FUN_004086f0("HERO_JUMP",0x3f800000);
    return 0;
  }
  iVar5 = **(int **)(*(int *)(unaff_EDI + 0xef4) + 4);
  if ((*(ushort *)(*(int *)(unaff_EDI + 0xef4) + 0x1f0) & 3) == 0) {
    iVar5 = (**(code **)(iVar5 + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar5 + 0x1c8) + 0x70))(&local_c);
    fVar1 = *(float *)(unaff_EDI + 0xc) - fStack_10;
    *(float *)(unaff_EDI + 0xf14) = fVar1;
    if (fVar1 < 0.0) {
      return 0;
    }
    if (*(float *)(unaff_EDI + 0xf18) < fVar1) {
      return 0;
    }
  }
  else {
    local_c = *(undefined4 *)(unaff_EDI + 0xc);
    puVar10 = &local_c;
    local_8 = *(float *)(unaff_EDI + 0x1c4) + *(float *)(unaff_EDI + 0x10) +
              *(float *)(unaff_EDI + 0xf1c);
    uVar9 = 0x41e0fa;
    (**(code **)(iVar5 + 0x3c))(puVar10,unaff_EDI + 0xf14);
    cVar3 = FUN_00405b20(uVar9,puVar10);
    if (cVar3 == '\0') {
      return 0;
    }
  }
  pfVar6 = (float *)(unaff_EDI + 0xf14);
  *(byte *)(unaff_EDI + 0x1fc) = *(byte *)(unaff_EDI + 0x1fc) & 0xfb;
  if ((*(ushort *)(iStack_28 + 0x1f0) & 2) != 0) {
    FUN_0040e840(unaff_EDI,1,0);
    *(byte *)(unaff_EDI + 0x1fc) = *(byte *)(unaff_EDI + 0x1fc) & 0xfb;
    if (((*(char *)(unaff_EDI + 0x28e) == '\0') && ('\0' < *(char *)(unaff_EDI + 0x22a))) ||
       ((*(short *)(unaff_EDI + 0x288) != 0 &&
        ('\0' < (char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1))))) {
      fVar1 = *pfVar6 + 1.5;
    }
    else {
      if (((*(char *)(unaff_EDI + 0x28e) != '\0') || (-1 < *(char *)(unaff_EDI + 0x22a))) &&
         ((*(short *)(unaff_EDI + 0x288) == 0 ||
          (-1 < (char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1))))) goto LAB_0041e4e5;
      fVar1 = *pfVar6 - 1.5;
    }
    *pfVar6 = fVar1;
    FUN_00401540();
    goto LAB_0041e4e0;
  }
  if (ABS(*(float *)(iStack_28 + 0x200)) <= 0.01) {
    FUN_0040e840(unaff_EDI,1,0);
    *(byte *)(unaff_EDI + 0x1fc) = *(byte *)(unaff_EDI + 0x1fc) & 0xfb;
    if (*(char *)(unaff_EDI + 0x28e) == '\0') {
      if (*(char *)(unaff_EDI + 0x228) < '\x01') {
        if (*(char *)(unaff_EDI + 0x28e) != '\0') goto LAB_0041e4e5;
        if (*(char *)(unaff_EDI + 0x228) < '\0') {
          fVar1 = *pfVar6 - 1.5;
          goto LAB_0041e443;
        }
      }
      else {
        fVar1 = *pfVar6 + 1.5;
LAB_0041e443:
        *pfVar6 = fVar1;
      }
      if (*(char *)(unaff_EDI + 0x28e) == '\0') {
        if (*(char *)(unaff_EDI + 0x228) < '\x01') {
          if ((*(char *)(unaff_EDI + 0x28e) != '\0') || (-1 < *(char *)(unaff_EDI + 0x228)))
          goto LAB_0041e4e5;
          FUN_00401540();
          if (*(int *)(unaff_EDI + 0x534) != 1) {
            *(undefined4 *)(unaff_EDI + 0x534) = 1;
            FUN_004100c0(1);
          }
        }
        else {
          FUN_00401540();
          if (*(int *)(unaff_EDI + 0x534) != 0) {
            *(undefined4 *)(unaff_EDI + 0x534) = 0;
            FUN_004100c0(0);
          }
        }
LAB_0041e4e0:
        FUN_00496f90();
      }
    }
  }
  else {
    FUN_0040e840(unaff_EDI,1,0);
    fVar1 = *(float *)(unaff_EDI + 0xf0c) + *(float *)(iStack_28 + 0x200) * 0.1;
    *(float *)(unaff_EDI + 0xf0c) = fVar1;
    if (5.0 < ABS(fVar1)) {
      if (fVar1 == 0.0) {
        *(undefined4 *)(unaff_EDI + 0xf0c) = 0;
      }
      else if (fVar1 <= 0.0) {
        *(undefined4 *)(unaff_EDI + 0xf0c) = 0xc0a00000;
      }
      else {
        *(undefined4 *)(unaff_EDI + 0xf0c) = 0x40a00000;
      }
    }
    local_24 = *(float *)(unaff_EDI + 0xf0c);
    if (*(char *)(unaff_EDI + 0x28e) == '\0') {
      if (*(char *)(unaff_EDI + 0x228) < '\x01') {
        if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x228) < '\0')) {
          local_24 = local_24 - 1.5;
        }
      }
      else {
        local_24 = local_24 + 1.5;
      }
    }
    fVar1 = local_24 + *pfVar6;
    *pfVar6 = fVar1;
    if ((fVar1 <= 0.0) || (*(float *)(unaff_EDI + 0xf18) <= fVar1)) {
      if (*(char *)(unaff_EDI + 0x28e) == '\0') {
        if (*(char *)(unaff_EDI + 0x228) < '\x01') {
          if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x228) < '\0'))
          goto LAB_0041e3d4;
        }
        else if (*(int *)(unaff_EDI + 0x534) != 0) {
          *(undefined4 *)(unaff_EDI + 0x534) = 0;
          FUN_004100c0(0);
        }
      }
    }
    else if (local_24 <= 0.1) {
      if (local_24 < 0.01) {
LAB_0041e3d4:
        if (*(int *)(unaff_EDI + 0x534) != 1) {
          *(undefined4 *)(unaff_EDI + 0x534) = 1;
          FUN_004100c0(1);
        }
      }
    }
    else if (*(int *)(unaff_EDI + 0x534) != 0) {
      *(undefined4 *)(unaff_EDI + 0x534) = 0;
      FUN_004100c0(0);
    }
  }
LAB_0041e4e5:
  if ((*(ushort *)(iStack_28 + 0x1f0) & 3) == 0) {
    iVar5 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0xef4) + 4) + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar5 + 0x1c8) + 0x70))(&fStack_10);
    if (*pfVar6 < 0.0) {
      *pfVar6 = 0.0;
    }
    if (*(float *)(unaff_EDI + 0xf18) < *pfVar6) {
      *pfVar6 = *(float *)(unaff_EDI + 0xf18);
    }
    fStack_1c = *pfVar6 + fStack_14;
    fStack_18 = fStack_10;
  }
  else {
    uVar9 = 0x41e571;
    (**(code **)(**(int **)(iStack_28 + 4) + 0x3c))(&fStack_18);
    FUN_00405d00(uVar9);
  }
  if ((*(ushort *)((int)unaff_EBX + 0x1f0) & 1) != 0) goto LAB_0041ea7a;
  if ((*(ushort *)((int)unaff_EBX + 0x1f0) & 2) == 0) {
    iVar5 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0xef4) + 4) + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar5 + 0x1c8) + 0x70))(&fStack_14);
    fVar1 = ABS(fStack_14 - *(float *)(unaff_EDI + 0xc));
    fVar2 = *(float *)(unaff_EDI + 0xf18) * 0.5;
    if (fVar2 <= fVar1) {
      fVar2 = (1.0 - (fVar1 - fVar2) / fVar2) * 30.0;
    }
    else {
      fVar2 = (fVar1 * 30.0) / fVar2;
    }
    fStack_18 = fVar1 * *(float *)((int)unaff_EBX + 0x200) + fVar2 + fStack_10;
    goto LAB_0041ea7a;
  }
  *(float *)(unaff_EDI + 0xf0c) = *(float *)(unaff_EDI + 0xf0c) * 0.97;
  *(float *)(unaff_EDI + 0xf10) = *(float *)(unaff_EDI + 0xf10) * 0.986;
  iVar5 = (**(code **)(**(int **)(*(int *)(unaff_EDI + 0xef4) + 4) + 0x3c))();
  (**(code **)(*(int *)**(undefined4 **)(iVar5 + 0x1c8) + 0x70))(&fStack_14);
  unaff_EBX = (*(float *)(unaff_EDI + 0x1c4) + *(float *)(unaff_EDI + 0x10) +
              *(float *)(unaff_EDI + 0xf1c)) - fStack_14;
  fVar7 = (float10)FUN_005deb8a();
  fVar7 = (float10)FUN_0041f890(0x3fc90fdb,(float)fVar7);
  fVar1 = (float)fVar7;
  *(float *)(unaff_EDI + 0xf08) = fVar1;
  if (*pfVar6 <= 0.1) {
    *(undefined4 *)(unaff_EDI + 0xf0c) = 0;
    *(undefined4 *)(unaff_EDI + 0xf10) = 0;
  }
  else {
    cVar3 = *(char *)(unaff_EDI + 0x28e);
    if (*(float *)(unaff_EDI + 0xf18) <= 50.0) {
      if (cVar3 == '\0') {
        cVar4 = *(char *)(unaff_EDI + 0x228);
      }
      else {
        cVar4 = '\0';
      }
      if ((cVar4 == *(char *)(unaff_EDI + 0x229)) || (cVar3 != '\0')) {
        cVar3 = '\0';
      }
      else {
        cVar3 = *(char *)(unaff_EDI + 0x228);
      }
      fVar7 = (float10)FUN_005de620();
    }
    else {
      if (50.0 <= *pfVar6) {
        if (cVar3 == '\0') {
          cVar4 = *(char *)(unaff_EDI + 0x228);
        }
        else {
          cVar4 = '\0';
        }
        if ((cVar4 == *(char *)(unaff_EDI + 0x229)) || (cVar3 != '\0')) {
          cVar3 = '\0';
        }
        else {
          cVar3 = *(char *)(unaff_EDI + 0x228);
        }
        *(float *)(unaff_EDI + 0xf10) = (float)(int)cVar3 * 0.02 + *(float *)(unaff_EDI + 0xf10);
        goto LAB_0041e7c5;
      }
      if (cVar3 == '\0') {
        cVar4 = *(char *)(unaff_EDI + 0x228);
      }
      else {
        cVar4 = '\0';
      }
      if ((cVar4 == *(char *)(unaff_EDI + 0x229)) || (cVar3 != '\0')) {
        cVar3 = '\0';
      }
      else {
        cVar3 = *(char *)(unaff_EDI + 0x228);
      }
      fVar7 = (float10)FUN_005de620();
    }
    *(float *)(unaff_EDI + 0xf10) =
         (float)fVar7 * (float)(int)cVar3 * 0.02 + *(float *)(unaff_EDI + 0xf10);
  }
LAB_0041e7c5:
  fVar2 = *(float *)(unaff_EDI + 0xf10) - (fVar1 * 0.002) / 1.5707964;
  *(float *)(unaff_EDI + 0xf10) = fVar2;
  if (0.06283186 < ABS(fVar2)) {
    if (fVar2 == 0.0) {
      *(undefined4 *)(unaff_EDI + 0xf10) = 0;
    }
    else if (fVar2 <= 0.0) {
      *(undefined4 *)(unaff_EDI + 0xf10) = 0xbd80adfd;
    }
    else {
      *(undefined4 *)(unaff_EDI + 0xf10) = 0x3d80adfd;
    }
  }
  if (0.31415927 < ABS(*(float *)(unaff_EDI + 0xf0c))) {
    if (*(float *)(unaff_EDI + 0xf0c) == 0.0) {
      iStack_28 = 0;
    }
    else if (*(float *)(unaff_EDI + 0xf0c) <= 0.0) {
      iStack_28 = -1;
    }
    else {
      iStack_28 = 1;
    }
    *(float *)(unaff_EDI + 0xf0c) = (float)iStack_28 * 3.1415927 * 0.1;
  }
  if (1.5707964 < ABS(fVar1)) {
    if (fVar1 == 0.0) {
      iStack_28 = 0;
    }
    else if (fVar1 <= 0.0) {
      iStack_28 = -1;
    }
    else {
      iStack_28 = 1;
    }
    *(float *)(unaff_EDI + 0xf08) = (float)iStack_28 * 3.1415927 * 0.5;
  }
  fVar1 = *(float *)(unaff_EDI + 0xf10) * 0.014 + *(float *)(unaff_EDI + 0xf0c);
  *(float *)(unaff_EDI + 0xf0c) = fVar1;
  fVar1 = fVar1 + *(float *)(unaff_EDI + 0xf08);
  *(float *)(unaff_EDI + 0xf08) = fVar1;
  fVar7 = (float10)FUN_00401740(1.5707964 - fVar1);
  fVar1 = *pfVar6;
  fVar8 = (float10)FUN_00401760(1.5707964 - *(float *)(unaff_EDI + 0xf08));
  fStack_1c = fStack_14 + (float)(fVar7 * (float10)fVar1);
  fStack_18 = fStack_10 + (float)(fVar8 * (float10)*pfVar6);
LAB_0041ea7a:
  *(float *)(unaff_EDI + 0x1d0) = fStack_1c;
  *(float *)(unaff_EDI + 0x1d4) =
       fStack_18 - (*(float *)(unaff_EDI + 0xf1c) + *(float *)(unaff_EDI + 0x1c4));
  *(float *)(unaff_EDI + 0x1d0) = *(float *)(unaff_EDI + 0x1d0) - *(float *)(unaff_EDI + 0xc);
  *(float *)(unaff_EDI + 0x1d4) = *(float *)(unaff_EDI + 0x1d4) - *(float *)(unaff_EDI + 0x10);
  if ((*(byte *)((int)unaff_EBX + 0x1f0) & 2) == 0) {
    if ((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x228) != '\0')) {
      *(uint *)(unaff_EDI + 0x1090) = (uint)(*(int *)(unaff_EDI + 0x534) == 0) * 2 + -1;
      return 1;
    }
    *(undefined4 *)(unaff_EDI + 0x1098) = 1;
    return 1;
  }
  if (((*(char *)(unaff_EDI + 0x28e) == '\0') && ('\0' < *(char *)(unaff_EDI + 0x22a))) ||
     ((*(short *)(unaff_EDI + 0x288) != 0 &&
      ('\0' < (char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1))))) {
    *(undefined4 *)(unaff_EDI + 0x1094) = 1;
    return 1;
  }
  if (((*(char *)(unaff_EDI + 0x28e) == '\0') && (*(char *)(unaff_EDI + 0x22a) < '\0')) ||
     ((*(short *)(unaff_EDI + 0x288) != 0 &&
      ((char)((0 < *(short *)(unaff_EDI + 0x288)) * '\x02' + -1) < '\0')))) {
    *(undefined4 *)(unaff_EDI + 0x1094) = 0xffffffff;
    return 1;
  }
  *(undefined4 *)(unaff_EDI + 0x109c) = 1;
  return 1;
}

