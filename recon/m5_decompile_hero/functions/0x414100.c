// rea decompile_all
// name: FUN_00414100
// address: 0x414100
// body: available
// range: 0x414100-0x4141b2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00414100(void)

{
  char cVar1;
  int in_ECX;
  undefined4 local_2c;
  undefined4 local_28;
  float local_24;
  float local_20;
  float local_14;
  
  if (*(char *)(in_ECX + 0x551) != '\0') {
    local_2c = 0;
    local_28 = *(undefined4 *)(in_ECX + 0x1c4);
    local_24 = *(float *)(in_ECX + 0x1c8) + *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc);
    local_20 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x1cc);
    cVar1 = FUN_0043b5b0(&local_24,&local_2c,0x20);
    if (cVar1 != '\0') {
      *(float *)(in_ECX + 0x10) =
           (local_14 * *(float *)(in_ECX + 0x1c4) - *(float *)(in_ECX + 0x1c4)) +
           *(float *)(in_ECX + 0x10);
    }
    *(undefined1 *)(in_ECX + 0x551) = 0;
  }
  FUN_00439960();
  return;
}

