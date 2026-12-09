// rea decompile_all
// name: FUN_0042c800
// address: 0x42c800
// body: available
// range: 0x42c800-0x42c9f6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042c800(undefined4 param_1,undefined4 *param_2)

{
  rsize_t _DstSize;
  undefined4 uVar1;
  void *_Memory;
  rsize_t _DstSize_00;
  undefined4 *in_EAX;
  void *_Dst;
  undefined4 uVar2;
  int in_ECX;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined8 uVar7;
  uint local_8;
  
  uVar1 = *in_EAX;
  iVar4 = *(int *)(in_ECX + 4);
  if (iVar4 == 0) {
    iVar5 = 0;
    iVar3 = 0;
  }
  else {
    iVar5 = *(int *)(in_ECX + 0xc) - iVar4 >> 2;
    iVar3 = *(int *)(in_ECX + 8) - iVar4 >> 2;
  }
  uVar7 = CONCAT44(iVar5,iVar4);
  if (iVar3 == 0x3fffffff) {
    uVar7 = FUN_00525980();
  }
  local_8 = (uint)((ulonglong)uVar7 >> 0x20);
  iVar4 = (int)uVar7;
  if (iVar4 == 0) {
    iVar5 = 0;
  }
  else {
    iVar5 = *(int *)(in_ECX + 8) - iVar4 >> 2;
  }
  if (local_8 < iVar5 + 1U) {
    if (0x3fffffff - (local_8 >> 1) < local_8) {
      local_8 = 0;
    }
    else {
      local_8 = local_8 + (local_8 >> 1);
    }
    if (iVar4 == 0) {
      iVar5 = 0;
    }
    else {
      iVar5 = *(int *)(in_ECX + 8) - iVar4 >> 2;
    }
    if (local_8 < iVar5 + 1U) {
      if (iVar4 == 0) {
        iVar4 = 0;
      }
      else {
        iVar4 = *(int *)(in_ECX + 8) - iVar4 >> 2;
      }
      local_8 = iVar4 + 1;
    }
    if (local_8 == 0) {
      _Dst = (void *)FUN_005c324a(0);
    }
    else {
      _Dst = (void *)FUN_004867a0();
    }
    iVar4 = (int)param_2 - (int)*(void **)(in_ECX + 4) >> 2;
    _DstSize = iVar4 * 4;
    if (iVar4 != 0) {
      _memmove_s(_Dst,_DstSize,*(void **)(in_ECX + 4),_DstSize);
    }
    *(undefined4 *)(_DstSize + (int)_Dst) = uVar1;
    iVar4 = *(int *)(in_ECX + 8) - (int)param_2 >> 2;
    if (iVar4 != 0) {
      _DstSize_00 = iVar4 * 4;
      _memmove_s((void *)(_DstSize + 4 + (int)_Dst),_DstSize_00,param_2,_DstSize_00);
    }
    _Memory = *(void **)(in_ECX + 4);
    if (_Memory == (void *)0x0) {
      iVar4 = 0;
    }
    else {
      iVar4 = *(int *)(in_ECX + 8) - (int)_Memory >> 2;
      _free(_Memory);
    }
    *(void **)(in_ECX + 0xc) = (void *)((int)_Dst + local_8 * 4);
    *(int *)(in_ECX + 8) = (int)_Dst + iVar4 * 4 + 4;
    *(void **)(in_ECX + 4) = _Dst;
    return;
  }
  iVar4 = *(int *)(in_ECX + 8);
  if (iVar4 - (int)param_2 >> 2 == 0) {
    FUN_004e7390();
    puVar6 = *(undefined4 **)(in_ECX + 8);
    iVar4 = 1 - ((int)puVar6 - (int)param_2 >> 2);
    if (iVar4 != 0) {
      for (; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = uVar1;
        puVar6 = puVar6 + 1;
      }
    }
    *(int *)(in_ECX + 8) = *(int *)(in_ECX + 8) + 4;
    puVar6 = (undefined4 *)(*(int *)(in_ECX + 8) + -4);
    if (param_2 != puVar6) {
      do {
        *param_2 = uVar1;
        param_2 = param_2 + 1;
      } while (param_2 != puVar6);
      return;
    }
  }
  else {
    uVar2 = FUN_004e7390();
    iVar5 = (iVar4 + -4) - (int)param_2 >> 2;
    *(undefined4 *)(in_ECX + 8) = uVar2;
    if (0 < iVar5) {
      _memmove_s((void *)(iVar4 + iVar5 * -4),iVar5 * 4,param_2,iVar5 * 4);
    }
    puVar6 = param_2 + 1;
    for (; param_2 != puVar6; param_2 = param_2 + 1) {
      *param_2 = uVar1;
    }
  }
  return;
}

