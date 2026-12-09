// rea decompile_all
// name: FUN_004989a0
// address: 0x4989a0
// body: available
// range: 0x4989a0-0x498b99 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004989a0(void)

{
  uint uVar1;
  int iVar2;
  char *_Str;
  int in_ECX;
  uint uVar3;
  int iVar4;
  long local_8;
  
  iVar4 = 0;
  local_8 = 0;
  uVar3 = 0;
  while ((*(int *)(in_ECX + 0x34) != 0 &&
         (uVar3 < (uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38)))) {
    if ((*(int *)(in_ECX + 0x34) == 0) ||
       ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar3)) {
      FUN_005c393c();
    }
    uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar4);
    iVar2 = FUN_004283b0();
    if (((iVar2 == 0) && (0xf < uVar1)) && (uVar1 == 0x10)) {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar3)) {
        FUN_005c393c();
      }
      iVar2 = iVar4 + 0x1c + *(int *)(in_ECX + 0x34);
      if (*(uint *)(iVar4 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
        local_8 = _atol((char *)(iVar2 + 4));
        uVar3 = uVar3 + 1;
        iVar4 = iVar4 + 0x38;
      }
      else {
        local_8 = _atol(*(char **)(iVar2 + 4));
        uVar3 = uVar3 + 1;
        iVar4 = iVar4 + 0x38;
      }
    }
    else {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar3)) {
        FUN_005c393c();
      }
      uVar1 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar4);
      iVar2 = FUN_004283b0();
      if (((iVar2 == 0) && (0xe < uVar1)) && (uVar1 == 0xf)) {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar3)) {
          FUN_005c393c();
        }
        iVar2 = *(int *)(in_ECX + 0x34) + 0x1c + iVar4;
        if (*(uint *)(*(int *)(in_ECX + 0x34) + 0x34 + iVar4) < 0x10) {
          _Str = (char *)(iVar2 + 4);
        }
        else {
          _Str = *(char **)(iVar2 + 4);
        }
        _atol(_Str);
      }
      uVar3 = uVar3 + 1;
      iVar4 = iVar4 + 0x38;
    }
  }
  FUN_004315e0(local_8);
  return;
}

