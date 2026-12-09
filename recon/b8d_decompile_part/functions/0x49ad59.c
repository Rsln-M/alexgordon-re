// rea decompile_all
// name: FUN_0049ad59
// address: 0x49ad59
// body: available
// range: 0x49ad59-0x49adca inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0049ad59(void)

{
  int iVar1;
  int unaff_ESI;
  undefined1 *puStack00000008;
  undefined1 auStack_1c [4];
  uint local_18;
  int iStack_14;
  undefined4 uStack_10;
  TypeDescriptor *pTStack_c;
  TypeDescriptor *local_8;
  undefined4 local_4;
  
  puStack00000008 = auStack_1c;
  local_4 = 0xf;
  local_8 = (TypeDescriptor *)0x0;
  local_18 = local_18 & 0xffffff00;
  FUN_00403990(unaff_ESI + 0xdc,0,0xffffffff);
  iStack_14 = FUN_0048db00();
  if (iStack_14 != 0) {
    local_4 = 0;
    local_8 = &Sexy::cParticleInterface::RTTI_Type_Descriptor;
    pTStack_c = &sObject::RTTI_Type_Descriptor;
    uStack_10 = 0;
    local_18 = 0x49ada7;
    iVar1 = FUN_005c4c78();
    if (iVar1 != 0) {
      *(int *)(unaff_ESI + 0xf8) = iVar1 + 0xdc;
    }
  }
  *(undefined4 *)(unaff_ESI + 0x234) = *(undefined4 *)(unaff_ESI + 0xf8);
  return;
}

