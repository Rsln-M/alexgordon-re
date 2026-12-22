// rea decompile_all
// name: FUN_004a67d0
// address: 0x4a67d0
// body: available
// range: 0x4a67d0-0x4a6cd8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a67d0(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  char *pcStack_1b4;
  char *local_1b0;
  undefined4 uStack_1ac;
  int local_17c;
  undefined1 *local_178;
  void *local_170;
  undefined4 local_160;
  uint local_15c;
  void *local_154;
  uint local_140;
  void *local_138;
  int local_128;
  uint local_124;
  char local_120 [260];
  uint local_1c;
  void *local_14;
  undefined1 *puStack_10;
  undefined4 local_c;
  
  local_c = 0xffffffff;
  puStack_10 = &LAB_005e5076;
  local_14 = ExceptionList;
  local_1c = DAT_006245e0 ^ (uint)&local_17c;
  ExceptionList = &local_14;
  local_17c = param_1;
  iVar3 = *(int *)(param_1 + 0x14e0);
  uVar5 = 0;
  if (*(int *)(iVar3 + 0x1d0) != 0) {
    do {
      iVar3 = *(int *)(*(int *)(iVar3 + 0x1c8) + uVar5 * 4);
      if (*(short *)(*(int *)(iVar3 + 0x2c) + 4) == 0xd3) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        uVar2 = FUN_0047e700();
        *(undefined1 *)(iVar3 + 0x249) = uVar2;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(undefined1 *)(iVar3 + 0x1c7) =
             *(undefined1 *)
              (DAT_0062f8c0 + 0x4c +
              ((uint)*(byte *)(iVar3 + 0x1c1) + (uint)*(byte *)(iVar3 + 0x1c0) * 0x14) * 8);
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if ((uint)*(byte *)(iVar3 + 0x1c0) <= *(uint *)(DAT_0062f8c0 + 0x2c)) {
          if (DAT_0062f8bc == 0) {
            FUN_005c393c();
          }
          if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
            FUN_005c393c();
          }
          if ((uint)*(byte *)(iVar3 + 0x1c0) == *(uint *)(DAT_0062f8c0 + 0x2c)) {
            if (DAT_0062f8bc == 0) {
              FUN_005c393c();
            }
            if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
              FUN_005c393c();
            }
            if (*(uint *)(DAT_0062f8c0 + 0x3c) < (uint)*(byte *)(iVar3 + 0x1c1)) goto LAB_004a69ff;
          }
          if (DAT_0062f8bc == 0) {
            FUN_005c393c();
          }
          if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
            FUN_005c393c();
          }
          if (*(int *)(DAT_0062f8c0 + 0x40) < (int)(uint)*(byte *)(iVar3 + 0x1c2)) {
            if (DAT_0062f8bc == 0) {
              FUN_005c393c();
            }
            if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
              FUN_005c393c();
            }
          }
        }
LAB_004a69ff:
        FUN_0041fb70();
      }
      iVar3 = *(int *)(local_17c + 0x14e0);
      uVar5 = uVar5 + 1;
    } while (uVar5 < *(uint *)(iVar3 + 0x1d0));
  }
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  local_178 = (undefined1 *)&uStack_1ac;
  local_1b0 = (char *)0x5;
  pcStack_1b4 = "level";
  FUN_00403ad0();
  local_1b0 = (char *)0x4a6a7a;
  FUN_0048b100();
  local_c = 0;
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  local_178 = (undefined1 *)&pcStack_1b4;
  local_1b0 = (char *)((uint)local_1b0 & 0xffffff00);
  FUN_00403ad0("stage",5);
  FUN_0048b100();
  uStack_1ac = 0x4a6b18;
  __snprintf(local_120,0x100,"%s %d %s %d");
  if (0xf < local_15c) {
    _free(local_170);
  }
  local_c = 0xffffffff;
  local_15c = 0xf;
  local_160 = 0;
  local_170 = (void *)((uint)local_170 & 0xffffff00);
  if (0xf < local_140) {
    _free(local_154);
  }
  pcVar4 = local_120;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  FUN_00403ad0();
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  if (DAT_0062f8bc == 0) {
    FUN_005c393c();
  }
  if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
    FUN_005c393c();
  }
  __snprintf(local_120,0x100,"map%d-%d");
  local_178 = (undefined1 *)((int)register0x00000010 + -0x1a8);
  pcVar4 = local_120;
  do {
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  uStack_1ac = (int)pcVar4 - (int)(local_120 + 1);
  local_1b0 = local_120;
  pcStack_1b4 = (char *)0x4a6c39;
  FUN_00403ad0();
  uStack_1ac = 0x4a6c42;
  FUN_0048b100();
  local_c = 1;
  if (local_128 == 0) {
    pcVar4 = local_120;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    FUN_00403ad0();
  }
  else {
    FUN_00403990();
  }
  if (0xf < local_124) {
    _free(local_138);
  }
  ExceptionList = local_14;
  __security_check_cookie(local_1c ^ (uint)&local_17c);
  return;
}

