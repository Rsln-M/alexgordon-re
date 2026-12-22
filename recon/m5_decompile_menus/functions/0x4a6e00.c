// rea decompile_all
// name: FUN_004a6e00
// address: 0x4a6e00
// body: available
// range: 0x4a6e00-0x4a6e27 inclusive
// range: 0x4a6e30-0x4a73cc inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a6e00(int param_1)

{
  int *piVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  
  iVar5 = param_1;
  if (*(int *)(param_1 + 0x14e0) == 0) {
    return;
  }
  uVar6 = 0;
  iVar7 = 0;
  if (*(int *)(*(int *)(param_1 + 0x14e0) + 0x1d0) == 0) {
    return;
  }
  do {
    iVar8 = *(int *)(*(int *)(*(int *)(param_1 + 0x14e0) + 0x1c8) + uVar6 * 4);
    if (*(short *)(*(int *)(iVar8 + 0x2c) + 4) == 0xd3) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar7 = iVar8;
      if (*(uint *)(DAT_0062f8c0 + 0x28) == (uint)*(byte *)(iVar8 + 0x1c0)) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if (*(uint *)(DAT_0062f8c0 + 0x30) == (uint)*(byte *)(iVar8 + 0x1c1)) break;
      }
    }
    uVar6 = uVar6 + 1;
  } while (uVar6 < *(uint *)(*(int *)(param_1 + 0x14e0) + 0x1d0));
  if (iVar7 == 0) {
    return;
  }
  if (*(char *)(iVar7 + 0x1c2) != '\0') {
    if (DAT_0062f8bc == 0) {
      FUN_005c393c();
    }
    if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
      FUN_005c393c();
    }
    if (*(char *)(DAT_0062f8c0 + 0x4c +
                 ((uint)*(byte *)(iVar7 + 0x1c1) + (uint)*(byte *)(iVar7 + 0x1c0) * 0x14) * 8) ==
        '\0') {
      if (*(int *)(param_1 + 0x1508) == 0) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if ((int)(uint)*(byte *)(iVar7 + 0x1c2) <= *(int *)(DAT_0062f8c0 + 0x40)) {
          *(int *)(param_1 + 0x161c) = iVar7;
          *(undefined4 *)(param_1 + 0x1508) = 1;
          goto LAB_004a7306;
        }
      }
      piVar1 = (int *)(param_1 + 0x14e0);
      *(undefined4 *)(param_1 + 0x1508) = 3;
      uVar9 = uVar6 + 1;
      param_1 = 0;
      uVar4 = uVar6;
      if (uVar9 < *(uint *)(*piVar1 + 0x1d0)) {
        do {
          iVar7 = *(int *)(*(int *)(iVar5 + 0x14e0) + 0x1c8);
          if (*(short *)(*(int *)(*(int *)(iVar7 + uVar6 * 4) + 0x2c) + 4) == 0xd3) {
            iVar7 = *(int *)(iVar7 + uVar9 * 4);
            if (*(char *)(iVar7 + 0x1c2) == '\0') goto LAB_004a70a5;
            if (DAT_0062f8bc == 0) {
              FUN_005c393c();
            }
            if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
              FUN_005c393c();
            }
            if (*(char *)(DAT_0062f8c0 + 0x4c +
                         ((uint)*(byte *)(iVar7 + 0x1c1) + (uint)*(byte *)(iVar7 + 0x1c0) * 0x14) *
                         8) != '\0') goto LAB_004a70a5;
          }
          uVar9 = uVar9 + 1;
        } while (uVar9 < *(uint *)(*(int *)(iVar5 + 0x14e0) + 0x1d0));
      }
      do {
        do {
          uVar4 = uVar4 - 1;
          if ((int)uVar4 < 0) goto LAB_004a70a9;
          iVar7 = *(int *)(*(int *)(iVar5 + 0x14e0) + 0x1c8);
        } while (*(short *)(*(int *)(*(int *)(iVar7 + uVar6 * 4) + 0x2c) + 4) != 0xd3);
        iVar7 = *(int *)(iVar7 + uVar4 * 4);
        if (*(char *)(iVar7 + 0x1c2) == '\0') break;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
      } while (*(char *)(DAT_0062f8c0 + 0x4c +
                        ((uint)*(byte *)(iVar7 + 0x1c1) + (uint)*(byte *)(iVar7 + 0x1c0) * 0x14) * 8
                        ) == '\0');
LAB_004a70a5:
      param_1 = iVar7;
LAB_004a70a9:
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(uint *)(DAT_0062f8c0 + 0x28) = (uint)*(byte *)(param_1 + 0x1c0);
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(uint *)(DAT_0062f8c0 + 0x30) = (uint)*(byte *)(param_1 + 0x1c1);
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar7 = DAT_0062f8c0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      if (*(uint *)(DAT_0062f8c0 + 0x2c) < *(uint *)(iVar7 + 0x28)) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(uint *)(DAT_0062f8c0 + 0x2c) = (uint)*(byte *)(param_1 + 0x1c0);
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(uint *)(DAT_0062f8c0 + 0x3c) = (uint)*(byte *)(param_1 + 0x1c1);
      }
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      iVar7 = DAT_0062f8c0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      if (*(int *)(iVar7 + 0x28) == *(int *)(DAT_0062f8c0 + 0x2c)) {
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        iVar7 = DAT_0062f8c0;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        if (*(uint *)(DAT_0062f8c0 + 0x3c) < *(uint *)(iVar7 + 0x30)) {
          if (DAT_0062f8bc == 0) {
            FUN_005c393c();
          }
          if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
            FUN_005c393c();
          }
          iVar7 = DAT_0062f8c0;
          if (DAT_0062f8bc == 0) {
            FUN_005c393c();
          }
          if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
            FUN_005c393c();
          }
          *(undefined4 *)(DAT_0062f8c0 + 0x3c) = *(undefined4 *)(iVar7 + 0x30);
        }
      }
      FUN_0041fb70();
      goto LAB_004a7306;
    }
  }
  *(undefined4 *)(param_1 + 0x1508) = 3;
LAB_004a7306:
  FUN_004a73d0();
  if (*(int *)(iVar5 + 0x1508) == 3) {
    iVar7 = *(int *)(iVar5 + 0x14d0);
    iVar8 = *(int *)(iVar5 + 0x14dc);
    *(undefined4 *)(iVar8 + 0x250) = *(undefined4 *)(iVar7 + 0xc);
    *(undefined4 *)(iVar8 + 0x254) = *(undefined4 *)(iVar7 + 0x10);
    *(undefined1 *)(iVar8 + 600) = 0;
  }
  fVar2 = *(float *)(*(int *)(iVar5 + 0x14d0) + 0xc);
  *(float *)(iVar5 + 0x1500) = fVar2;
  iVar8 = *(int *)(*(int *)(iVar5 + 0xa8) + 0x100) / 2;
  iVar7 = *(int *)(*(int *)(iVar5 + 0xa8) + 0x80) / 2;
  fVar3 = (float)(iVar8 - iVar7);
  if ((fVar3 <= fVar2) && (fVar3 = (float)(iVar7 - iVar8), fVar2 <= fVar3)) {
    return;
  }
  *(float *)(iVar5 + 0x1500) = fVar3;
  return;
}

