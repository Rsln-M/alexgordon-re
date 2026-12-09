// rea decompile_all
// name: FUN_0049add0
// address: 0x49add0
// body: available
// range: 0x49add0-0x49b2f0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049add0(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int in_ECX;
  uint uVar5;
  double dVar6;
  float *pfStack_64;
  long lStack_60;
  long lStack_5c;
  uint uStack_58;
  float local_54;
  undefined1 **ppuStack_50;
  float local_34;
  long local_30;
  long local_2c;
  long local_28;
  float local_24;
  float local_20;
  int local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  float local_10;
  float local_c;
  
  local_34 = 1.0;
  local_2c = 10;
  local_30 = 10;
  local_28 = 1;
  uVar5 = 0;
  while ((*(int *)(in_ECX + 0x34) != 0 &&
         (uVar5 < (uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38)))) {
    if ((*(int *)(in_ECX + 0x34) == 0) ||
       ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
      FUN_005c393c();
    }
    iVar3 = uVar5 * 0x38;
    uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar3);
    iVar2 = FUN_004283b0();
    if (((iVar2 == 0) && (0xb < uVar1)) && (uVar1 == 0xc)) {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
        FUN_005c393c();
      }
      iVar2 = *(int *)(in_ECX + 0x34) + 0x1c + iVar3;
      if (*(uint *)(*(int *)(in_ECX + 0x34) + 0x34 + iVar3) < 0x10) {
        ppuStack_50 = (undefined1 **)0x49af06;
        local_2c = _atol((char *)(iVar2 + 4));
        uVar5 = uVar5 + 1;
      }
      else {
        ppuStack_50 = (undefined1 **)0x49aeea;
        local_2c = _atol(*(char **)(iVar2 + 4));
        uVar5 = uVar5 + 1;
      }
    }
    else {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
        FUN_005c393c();
      }
      uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar3);
      iVar2 = FUN_004283b0();
      if (((iVar2 == 0) && (0xb < uVar1)) && (uVar1 == 0xc)) {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
          FUN_005c393c();
        }
        iVar2 = *(int *)(in_ECX + 0x34) + 0x1c + iVar3;
        if (*(uint *)(*(int *)(in_ECX + 0x34) + 0x34 + iVar3) < 0x10) {
          ppuStack_50 = (undefined1 **)0x49afe2;
          local_30 = _atol((char *)(iVar2 + 4));
          uVar5 = uVar5 + 1;
        }
        else {
          ppuStack_50 = (undefined1 **)0x49afc6;
          local_30 = _atol(*(char **)(iVar2 + 4));
          uVar5 = uVar5 + 1;
        }
      }
      else {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
          FUN_005c393c();
        }
        uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar3);
        iVar2 = FUN_004283b0();
        if (((iVar2 == 0) && (0xb < uVar1)) && (uVar1 == 0xc)) {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
            FUN_005c393c();
          }
          iVar2 = *(int *)(in_ECX + 0x34) + 0x1c + iVar3;
          if (*(uint *)(*(int *)(in_ECX + 0x34) + 0x34 + iVar3) < 0x10) {
            ppuStack_50 = (undefined1 **)0x49b0be;
            local_28 = _atol((char *)(iVar2 + 4));
            uVar5 = uVar5 + 1;
          }
          else {
            ppuStack_50 = (undefined1 **)0x49b0a2;
            local_28 = _atol(*(char **)(iVar2 + 4));
            uVar5 = uVar5 + 1;
          }
        }
        else {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
            FUN_005c393c();
          }
          uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar3);
          iVar2 = FUN_004283b0();
          if (((iVar2 == 0) && (10 < uVar1)) && (uVar1 == 0xb)) {
            if ((*(int *)(in_ECX + 0x34) == 0) ||
               ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
              FUN_005c393c();
            }
            iVar2 = *(int *)(in_ECX + 0x34) + 0x1c + iVar3;
            if (*(uint *)(*(int *)(in_ECX + 0x34) + 0x34 + iVar3) < 0x10) {
              ppuStack_50 = (undefined1 **)0x49b19a;
              dVar6 = _atof((char *)(iVar2 + 4));
              local_34 = (float)dVar6;
              uVar5 = uVar5 + 1;
            }
            else {
              ppuStack_50 = (undefined1 **)0x49b17e;
              dVar6 = _atof(*(char **)(iVar2 + 4));
              local_34 = (float)dVar6;
              uVar5 = uVar5 + 1;
            }
          }
          else {
            if ((*(int *)(in_ECX + 0x34) == 0) ||
               ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar5)) {
              FUN_005c393c();
            }
            uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar3);
            iVar3 = FUN_004283b0();
            if (((iVar3 == 0) && (0xf < uVar1)) && (uVar1 == 0x10)) {
              iVar3 = FUN_0048dfa0();
              if (*(uint *)(iVar3 + 0x34) < 0x10) {
                iVar3 = iVar3 + 0x20;
              }
              else {
                iVar3 = *(int *)(iVar3 + 0x20);
              }
              local_14 = (undefined1 *)&pfStack_64;
              FUN_00403890(iVar3);
              uVar4 = FUN_0048ac50();
              *(undefined4 *)(in_ECX + 0xdc) = uVar4;
            }
            uVar5 = uVar5 + 1;
          }
        }
      }
    }
  }
  local_18 = *(undefined4 *)(in_ECX + 0xdc);
  local_14 = *(undefined1 **)(in_ECX + 0x60);
  local_1c = *(int *)(in_ECX + 0x24);
  local_10 = (float)(*(int *)(in_ECX + 0x28) + *(int *)(in_ECX + 0x20));
  local_c = (float)(*(int *)(in_ECX + 0x2c) + local_1c);
  uStack_58 = (uint)*(byte *)(in_ECX + 0x70);
  local_24 = (float)*(int *)(in_ECX + 0x20);
  ppuStack_50 = &local_14;
  local_20 = (float)local_1c;
  local_54 = local_34;
  lStack_5c = local_30;
  lStack_60 = local_2c;
  pfStack_64 = &local_24;
  FUN_0042ad10(local_28);
  return;
}

