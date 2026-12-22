// rea decompile_all
// name: FUN_0042ad10
// address: 0x42ad10
// body: available
// range: 0x42ad10-0x42add5 inclusive
// range: 0x42ade0-0x42aeef inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042ad10(uint param_1,uint *param_2,uint param_3,uint param_4,undefined4 param_5,
                 undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  uint uVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  int iVar5;
  uint *in_ECX;
  uint uVar6;
  uint *unaff_ESI;
  undefined4 local_14;
  float local_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e25cb;
  local_c = ExceptionList;
  uVar1 = DAT_006245e0 ^ (int)register0x00000010 - 0x20U;
  ExceptionList = &local_c;
  *unaff_ESI = param_1;
  uVar6 = -(uint)((int)((ulonglong)param_1 * 0x3c >> 0x20) != 0) | (uint)((ulonglong)param_1 * 0x3c)
  ;
  puVar2 = (uint *)thunk_FUN_005c324a(-(uint)(0xfffffffb < uVar6) | uVar6 + 4,uVar1);
  local_4 = 0;
  if (puVar2 == (uint *)0x0) {
    puVar3 = (uint *)0x0;
  }
  else {
    puVar3 = puVar2 + 1;
    *puVar2 = param_1;
    _eh_vector_constructor_iterator_
              (puVar3,0x3c,param_1,(_func_void_void_ptr *)&LAB_0042bc80,FUN_0042bc90);
  }
  local_4 = 0xffffffff;
  unaff_ESI[1] = (uint)puVar3;
  unaff_ESI[2] = *param_2;
  unaff_ESI[3] = param_2[1];
  unaff_ESI[4] = *in_ECX;
  uVar1 = 0;
  unaff_ESI[5] = in_ECX[1];
  unaff_ESI[6] = param_3;
  unaff_ESI[7] = param_4;
  if (param_1 != 0) {
    do {
      iVar4 = DAT_00628aec * 0x343fd + 0x269ec3;
      iVar5 = iVar4 * 0x343fd + 0x269ec3;
      DAT_00628aec = iVar5 * 0x343fd + 0x269ec3;
      local_14 = (float)(iVar5 >> 0x10 & 0x7fff) * ((float)unaff_ESI[4] - (float)unaff_ESI[2]) *
                 3.0517578e-05 + (float)unaff_ESI[2];
      local_10 = (float)unaff_ESI[3] +
                 (float)(iVar4 >> 0x10 & 0x7fff) * ((float)unaff_ESI[5] - (float)unaff_ESI[3]) *
                 3.0517578e-05;
      FUN_0042b000(&local_14,param_5,param_6,param_7,param_8);
      uVar1 = uVar1 + 1;
    } while (uVar1 < param_1);
  }
  ExceptionList = local_c;
  return;
}

