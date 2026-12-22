// rea decompile_all
// name: FUN_004a7590
// address: 0x4a7590
// body: available
// range: 0x4a7590-0x4a7ba1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a7590(void)

{
  float *pfVar1;
  byte bVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  int *in_ECX;
  float10 fVar9;
  undefined1 auStack_ac [12];
  undefined4 uStack_a0;
  int *piStack_9c;
  undefined4 uStack_98;
  float *pfStack_94;
  undefined1 **ppuStack_90;
  float *pfStack_8c;
  int *piStack_88;
  undefined4 uStack_84;
  undefined1 *local_70;
  float local_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005eb2db;
  local_14 = ExceptionList;
  uStack_84 = DAT_006245e0 ^ (uint)(auStack_ac + 0x2c);
  ExceptionList = &local_14;
  if (*(int *)(*(int *)(DAT_0062f224 + 0x638) + 0x88) != 3) goto LAB_004a7b59;
  if ((in_ECX[0x542] == 1) && (in_ECX[0x587] != 0)) {
    piStack_88 = (int *)0x1a4;
    pfStack_8c = (float *)0x4a75f7;
    local_6c = (float)FUN_005c324a();
    local_c = 0;
    if (local_6c == 0.0) {
      piVar6 = (int *)0x0;
    }
    else {
      piStack_88 = (int *)(uint)*(byte *)(in_ECX[0x587] + 0x1c2);
      ppuStack_90 = (undefined1 **)0x6d;
      local_70 = auStack_ac;
      pfStack_8c = (float *)in_ECX;
      FUN_00403890("dlgBuyLevel");
      piVar6 = (int *)FUN_0049fa70();
    }
    local_c = 0xffffffff;
    piStack_88 = (int *)0x4a764f;
    (**(code **)(*piVar6 + 0x130))();
    in_ECX[0x542] = 2;
  }
  if (in_ECX[0x543] < 0x32) {
    iVar8 = *(int *)(in_ECX[0x2a] + 0x100);
    iVar7 = *(int *)(in_ECX[0x2a] + 0x80);
    *(undefined1 *)(in_ECX + 0x541) = 0;
    *(undefined1 *)((int)in_ECX + 0x1505) = 0;
    in_ECX[0x540] = (int)(float)(iVar8 / 2 - iVar7 / 2);
  }
  else if (in_ECX[0x543] < 0x2ef) {
    if (*(char *)((int)in_ECX + 0x1505) == '\0') {
      *(undefined1 *)(in_ECX + 0x541) = 1;
    }
  }
  else {
    iVar8 = *(int *)(in_ECX[0x2a] + 0x100);
    iVar7 = *(int *)(in_ECX[0x2a] + 0x80);
    *(undefined1 *)(in_ECX + 0x541) = 0;
    *(undefined1 *)((int)in_ECX + 0x1505) = 0;
    in_ECX[0x540] = (int)(float)(iVar7 / 2 - iVar8 / 2);
  }
  pfVar1 = (float *)(in_ECX + 0x53e);
  fVar3 = (float)in_ECX[0x540] - *pfVar1;
  fVar4 = ABS(fVar3);
  if ((fVar4 <= 0.1) || ((char)in_ECX[0x541] != '\0')) {
    *(undefined1 *)(in_ECX + 0x541) = 1;
    *(undefined1 *)((int)in_ECX + 0x1505) = 0;
    local_6c = fVar4;
  }
  else {
    if (fVar3 == 0.0) {
      local_6c = 0.0;
    }
    else if (fVar3 <= 0.0) {
      local_6c = -NAN;
    }
    else {
      local_6c = 1.4013e-45;
    }
    in_ECX[0x53d] = (int)((float)(int)local_6c * 0.05 + (float)in_ECX[0x53d]);
  }
  if ((char)in_ECX[0x541] != '\0') {
    in_ECX[0x53d] = (int)((float)in_ECX[0x53d] * 0.95);
  }
  if ((float)in_ECX[0x53d] <= 3.0) {
    if ((float)in_ECX[0x53d] < -3.0) {
      in_ECX[0x53d] = -0x3fc00000;
    }
  }
  else {
    in_ECX[0x53d] = 0x40400000;
  }
  if ((float)in_ECX[0x53d] <= fVar4) {
    if (fVar3 == 0.0) {
      iVar8 = 0;
    }
    else if (fVar3 <= 0.0) {
      iVar8 = -1;
    }
    else {
      iVar8 = 1;
    }
    if ((float)in_ECX[0x53d] == 0.0) {
      iVar7 = 0;
    }
    else if ((float)in_ECX[0x53d] <= 0.0) {
      iVar7 = -1;
    }
    else {
      iVar7 = 1;
    }
    if ((iVar8 == iVar7) && (fVar4 < 100.0)) {
      if (fVar3 == 0.0) {
        local_6c = 0.0;
      }
      else if (fVar3 <= 0.0) {
        local_6c = -NAN;
      }
      else {
        local_6c = 1.4013e-45;
      }
      local_70 = (undefined1 *)(fVar4 / 100.0);
      piStack_88 = (int *)0x4a78a4;
      fVar9 = (float10)FUN_005de620();
      local_70 = (undefined1 *)((float)fVar9 * 3.0 * (float)(int)local_6c);
      local_6c = ABS((float)local_70);
      if (local_6c < ABS((float)in_ECX[0x53d])) {
        in_ECX[0x53d] = (int)local_70;
      }
    }
  }
  else {
    *pfVar1 = (float)in_ECX[0x540];
    in_ECX[0x53d] = 0;
  }
  if (((char)in_ECX[0x58a] == '\0') && (in_ECX[0x587] == 0)) {
    *pfVar1 = *pfVar1 + (float)in_ECX[0x53d];
  }
  piStack_88 = (int *)0x4a7926;
  FUN_00437e60();
  piStack_88 = (int *)0x4a7933;
  FUN_0040a090();
  if ((char)in_ECX[0x58a] != '\0') {
    if (in_ECX[0x588] == 0) {
      if (DAT_0062f8bc == 0) {
        piStack_88 = (int *)0x4a7966;
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        piStack_88 = (int *)0x4a797b;
        FUN_005c393c();
      }
      piStack_88 = (int *)(*(int *)(DAT_0062f8c0 + 0x40) + in_ECX[0x589]);
      pfStack_8c = (float *)0x4a7992;
      FUN_004a6d80();
      if (in_ECX[0x589] == 0) {
        bVar2 = *(byte *)(in_ECX[0x587] + 0x1c0);
        piStack_88 = (int *)0x4a7a82;
        iVar8 = FUN_0047e4f0();
        *(uint *)(iVar8 + 0x20) = (uint)bVar2;
        bVar2 = *(byte *)(in_ECX[0x587] + 0x1c1);
        piStack_88 = (int *)0x4a7a97;
        iVar8 = FUN_0047e4f0();
        *(uint *)(iVar8 + 0x28) = (uint)bVar2;
        pfStack_8c = (float *)0x4a7aa0;
        FUN_004a6e00();
        in_ECX[0x587] = 0;
        *(undefined1 *)(in_ECX + 0x58a) = 0;
        pfStack_8c = (float *)0x4a7ab2;
        FUN_004a67d0();
        if (*(char *)((int)in_ECX + 0x1506) != '\0') {
          piStack_88 = (int *)0x4a7ac1;
          FUN_004a9130();
        }
        *(undefined1 *)((int)in_ECX + 0x1506) = 0;
      }
      else {
        iVar8 = in_ECX[0x587];
        in_ECX[0x588] = 10;
        in_ECX[0x589] = in_ECX[0x589] + -1;
        piStack_88 = (int *)0x0;
        ppuStack_90 = &local_70;
        local_70 = (undefined1 *)0x0;
        fStack_60 = (*(float *)(iVar8 + 0xc) -
                    *(float *)(*(int *)(iVar8 + 0x28) + 0x1c0) * _DAT_0062f548) + _DAT_00628aac +
                    _DAT_0062f550;
        pfStack_8c = &fStack_68;
        local_6c = -NAN;
        pfStack_94 = &local_6c;
        uStack_98 = 0;
        fStack_5c = (*(float *)(iVar8 + 0x10) -
                    *(float *)(*(int *)(iVar8 + 0x28) + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        piStack_9c = in_ECX + 0x567;
        fStack_68 = 713.0;
        fStack_64 = 16.0;
        uStack_a0 = 0x4a7a5b;
        piStack_88 = (int *)FUN_0047e7b0();
        pfStack_8c = (float *)0x4a7a67;
        FUN_0042c690();
      }
    }
    else {
      in_ECX[0x588] = in_ECX[0x588] + -1;
    }
  }
  if ((char)in_ECX[0x58c] != '\0') {
    in_ECX[0x58d] = in_ECX[0x58d] + 10;
    if ((in_ECX[0x58d] < 0x7d1) || (*(int *)(in_ECX[0x537] + 0x25c) != 3)) {
      iVar8 = in_ECX[0x537];
      fStack_68 = *(float *)(iVar8 + 0x14) + *(float *)(iVar8 + 0xc);
      fStack_60 = *(float *)(iVar8 + 0x1c) + fStack_68;
      fStack_64 = *(float *)(iVar8 + 0x18) + *(float *)(iVar8 + 0x10);
      fStack_5c = *(float *)(iVar8 + 0x20) + fStack_64;
      piStack_88 = (int *)0x4a7b32;
      cVar5 = FUN_00406230();
      if (cVar5 != '\0') goto LAB_004a7b3d;
    }
    piStack_88 = (int *)0x4a7b3d;
    FUN_004a8760();
  }
LAB_004a7b3d:
  piStack_88 = (int *)in_ECX[0x545];
  pfStack_8c = (float *)0x4a7b49;
  FUN_0042c280();
  piStack_88 = in_ECX + 0x28;
  pfStack_8c = (float *)0x4a7b55;
  FUN_00410590();
LAB_004a7b59:
  if (*(char *)((int)in_ECX + 0x1629) != '\0') {
    if (in_ECX[0x58b] < 1) {
      piStack_88 = (int *)0x4a7b7d;
      FUN_004a6740();
    }
    else {
      in_ECX[0x58b] = in_ECX[0x58b] + -1;
    }
  }
  piStack_88 = (int *)0x4a7b84;
  FUN_0049f4a0();
  piStack_88 = (int *)0x4a7b8e;
  (**(code **)(*in_ECX + 0x44))();
  ExceptionList = local_14;
  return;
}

