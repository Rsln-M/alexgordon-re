// rea decompile_all
// name: FUN_004414d0
// address: 0x4414d0
// body: available
// range: 0x4414d0-0x4415bf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_004414d0(void)

{
  code *pcVar1;
  float fVar2;
  undefined1 *in_EAX;
  int iVar3;
  uint uVar4;
  int unaff_EBX;
  undefined1 *unaff_EDI;
  
  iVar3 = (**(code **)(**(int **)(*(int *)(unaff_EBX + 0x70) + 0x170) + 0x50))();
  pcVar1 = *(code **)(**(int **)(*(int *)(unaff_EBX + 0x70) + 0x170) + 0x50);
  if (10000U - iVar3 < 200) {
    iVar3 = (*pcVar1)();
    fVar2 = (float)(10000 - iVar3) / 200.0;
    FUN_00406030(fVar2);
    iVar3 = FUN_00406030(fVar2);
    return iVar3;
  }
  uVar4 = (*pcVar1)();
  if (uVar4 < 1000) {
    uVar4 = (**(code **)(**(int **)(*(int *)(unaff_EBX + 0x70) + 0x170) + 0x50))();
    if ((uVar4 / 0x50 & 1) != 0) {
      return uVar4 * -0x33333333;
    }
  }
  in_EAX[2] = 0x80;
  in_EAX[1] = 0x80;
  *in_EAX = 0xff;
  in_EAX[3] = 0xff;
  unaff_EDI[2] = 0x18;
  unaff_EDI[1] = 0x18;
  *unaff_EDI = 0x20;
  unaff_EDI[3] = 0;
  return 0x18;
}

