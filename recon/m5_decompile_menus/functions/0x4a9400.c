// rea decompile_all
// name: FUN_004a9400
// address: 0x4a9400
// body: available
// range: 0x4a9400-0x4a949b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing reports a terminal call at 0x4a9497 to 0x49f400 FUN_0049f400 (external=false, thunk=false, hasNoReturn=false); fallthrough is excluded by Ghidra's flow model. The reason for the terminal flow is not established by this observation.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a9400(void)

{
  int iVar1;
  void *_Memory;
  undefined4 *_Memory_00;
  undefined4 *in_ECX;
  
  iVar1 = in_ECX[0x89];
  *in_ECX = Sexy::CShopMenu::vftable;
  in_ECX[0x22] = Sexy::CShopMenu::vftable;
  if ((iVar1 != 4) && (in_ECX[iVar1 * 0x18 + 0x40] != 0)) {
    in_ECX[iVar1 * 0x18 + 0x40] = 0;
    *(int *)(in_ECX[iVar1 * 0x18 + 0x38] + 0x20) = *(int *)(in_ECX[iVar1 * 0x18 + 0x38] + 0x20) + -2
    ;
    *(int *)(in_ECX[iVar1 * 0x18 + 0x38] + 0x24) = *(int *)(in_ECX[iVar1 * 0x18 + 0x38] + 0x24) + -2
    ;
  }
  _Memory = (void *)in_ECX[0x8a];
  if (_Memory != (void *)0x0) {
    FUN_0047e8f0();
    _free(_Memory);
  }
  _Memory_00 = (undefined4 *)in_ECX[0xd3];
  if (_Memory_00 != (undefined4 *)0x0) {
    *_Memory_00 = cParticleSystem::vftable;
    _free((void *)_Memory_00[2]);
    _free((void *)_Memory_00[4]);
    _free(_Memory_00);
  }
  FUN_0049f400();
  return;
}

