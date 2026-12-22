// rea decompile_all
// name: FUN_0041dc70
// address: 0x41dc70
// body: available
// range: 0x41dc70-0x41dec0 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1 FUN_0041dc70(float *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 unaff_ESI;
  float fVar3;
  int unaff_EDI;
  float10 extraout_ST0;
  float *pfVar4;
  undefined4 *puVar5;
  undefined1 uVar6;
  undefined4 local_2c;
  float local_28;
  float fStack_24;
  float fStack_20;
  undefined1 auStack_18 [4];
  undefined1 auStack_14 [4];
  float local_10;
  float local_c;
  
  fVar3 = *(float *)(unaff_EDI + 0xef4);
  local_28 = fVar3;
  if ((*(byte *)((int)fVar3 + 0x1f0) & 2) == 0) {
    *(undefined4 *)(unaff_EDI + 0xf1c) = 0xc1700000;
    iVar1 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
    (**(code **)(*(int *)**(undefined4 **)(iVar1 + 0x1c8) + 0x70))(&local_28);
    iVar1 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
    iVar1 = *(int *)(iVar1 + 0x1d0);
    iVar2 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
    (**(code **)(**(int **)(*(int *)(iVar2 + 0x1c8) + -4 + iVar1 * 4) + 0x70))(auStack_14);
    *(float *)(unaff_EDI + 0xf14) = *(float *)(unaff_EDI + 0xc) - local_28;
    if (local_28 <= *(float *)(unaff_EDI + 0xc)) {
      if (*(float *)(unaff_EDI + 0xc) <= local_10) {
        *param_1 = *(float *)(unaff_EDI + 0xc);
        fStack_24 = *(float *)((int)fVar3 + 0x200) * *(float *)(unaff_EDI + 0xf14) + fStack_24;
      }
      else {
        *param_1 = local_10;
        fStack_24 = local_c;
      }
    }
    else {
      *param_1 = local_28;
    }
    param_1[1] = fStack_24;
  }
  else {
    puVar5 = &local_2c;
    *(undefined4 *)(unaff_EDI + 0xf1c) = 0;
    local_2c = 0;
    local_10 = *(float *)(unaff_EDI + 0xc);
    pfVar4 = &local_10;
    local_c = *(float *)(unaff_EDI + 0x1c4) + *(float *)(unaff_EDI + 0x10) + 0.0;
    (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))(pfVar4,puVar5);
    FUN_00405b20(pfVar4,puVar5);
    pfVar4 = param_1;
    (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))(param_1);
    FUN_00405d00(pfVar4);
    *(undefined4 *)(unaff_EDI + 0xf14) = local_2c;
    fVar3 = local_28;
  }
  param_1[1] = param_1[1] - (*(float *)(unaff_EDI + 0x1c4) + *(float *)(unaff_EDI + 0xf1c));
  *(undefined4 *)(unaff_EDI + 0xf18) = 0;
  iVar1 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
  (**(code **)(*(int *)**(undefined4 **)(iVar1 + 0x1c8) + 0x70))(auStack_18);
  iVar1 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
  iVar1 = *(int *)(iVar1 + 0x1d0);
  iVar2 = (**(code **)(**(int **)((int)fVar3 + 4) + 0x3c))();
  (**(code **)(**(int **)(*(int *)(iVar2 + 0x1c8) + -4 + iVar1 * 4) + 0x70))(&fStack_24);
  uVar6 = (undefined1)((uint)unaff_ESI >> 0x18);
  if ((*(byte *)((int)fVar3 + 0x1f0) & 2) == 0) {
    *(float *)(unaff_EDI + 0xf18) = local_28 - fStack_20;
    return uVar6;
  }
  FUN_005deba0();
  *(float *)(unaff_EDI + 0xf18) = (float)extraout_ST0;
  return uVar6;
}

