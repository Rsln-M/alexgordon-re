// rea decompile_all
// name: FUN_00436390
// address: 0x436390
// body: available
// range: 0x436390-0x4364d9 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436390(int param_1)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int *in_ECX;
  undefined4 *puVar5;
  int *unaff_ESI;
  int iVar6;
  undefined4 local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  local_4 = 0xffffffff;
  puStack_8 = &LAB_005e239b;
  local_c = ExceptionList;
  uVar2 = DAT_006245e0 ^ (int)register0x00000010 - 0x18U;
  ExceptionList = &local_c;
  if ((void *)unaff_ESI[6] != (void *)0x0) {
    _free((void *)unaff_ESI[6]);
  }
  unaff_ESI[6] = 0;
  if ((void *)unaff_ESI[3] != (void *)0x0) {
    _free((void *)unaff_ESI[3]);
  }
  unaff_ESI[8] = param_1;
  unaff_ESI[3] = 0;
  unaff_ESI[7] = 0;
  iVar3 = *in_ECX;
  *unaff_ESI = iVar3;
  iVar6 = in_ECX[1];
  unaff_ESI[1] = iVar6;
  uVar4 = (iVar6 + 1) * (iVar3 + 1) * 2;
  unaff_ESI[2] = uVar4;
  iVar3 = thunk_FUN_005c324a(-(uint)((int)((ulonglong)uVar4 * 0x3c >> 0x20) != 0) |
                             (uint)((ulonglong)uVar4 * 0x3c),uVar2);
  local_4 = 0;
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar6 = uVar4 - 1;
    if (-1 < iVar6) {
      do {
        FUN_00401000(0x14);
        iVar6 = iVar6 + -1;
      } while (-1 < iVar6);
    }
  }
  local_4 = 0xffffffff;
  unaff_ESI[3] = iVar3;
  unaff_ESI[5] = unaff_ESI[1] + 1;
  uVar4 = (unaff_ESI[1] + 1) * (*unaff_ESI + 1);
  unaff_ESI[4] = *unaff_ESI + 1;
  lVar1 = (ulonglong)uVar4 * 0x18;
  iVar3 = thunk_FUN_005c324a(-(uint)((int)((ulonglong)lVar1 >> 0x20) != 0) | (uint)lVar1,uVar2);
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar6 = uVar4 - 1;
    if (-1 < iVar6) {
      puVar5 = (undefined4 *)(iVar3 + 0x10);
      do {
        *puVar5 = 0;
        puVar5 = puVar5 + 6;
        iVar6 = iVar6 + -1;
      } while (-1 < iVar6);
    }
  }
  unaff_ESI[6] = iVar3;
  FUN_004364e0(unaff_ESI,1);
  ExceptionList = local_c;
  return;
}

