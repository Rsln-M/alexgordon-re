// rea decompile_all
// name: FUN_004603f0
// address: 0x4603f0
// body: available
// range: 0x4603f0-0x4604b7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004603f0(void)

{
  undefined4 *_Memory;
  undefined4 *unaff_ESI;
  
  *unaff_ESI = cEntrance::vftable;
  if ((void *)unaff_ESI[0x9b] != (void *)0x0) {
    _free((void *)unaff_ESI[0x9b]);
    unaff_ESI[0x9b] = 0;
  }
  if ((void *)unaff_ESI[0x9d] != (void *)0x0) {
    _free((void *)unaff_ESI[0x9d]);
    unaff_ESI[0x9d] = 0;
  }
  _Memory = (undefined4 *)unaff_ESI[0x9e];
  if (_Memory != (undefined4 *)0x0) {
    *_Memory = cParticleSystem::vftable;
    _free((void *)_Memory[2]);
    _free((void *)_Memory[4]);
    _free(_Memory);
    unaff_ESI[0x9e] = 0;
  }
  if ((void *)unaff_ESI[0x91] != (void *)0x0) {
    _free((void *)unaff_ESI[0x91]);
    unaff_ESI[0x91] = 0;
  }
  if ((void *)unaff_ESI[0x92] != (void *)0x0) {
    _free((void *)unaff_ESI[0x92]);
    unaff_ESI[0x92] = 0;
  }
  if ((void *)unaff_ESI[0x93] != (void *)0x0) {
    _free((void *)unaff_ESI[0x93]);
    unaff_ESI[0x93] = 0;
  }
  *unaff_ESI = cInstance::vftable;
  unaff_ESI[0x1d] = cProto::vftable;
  return;
}

