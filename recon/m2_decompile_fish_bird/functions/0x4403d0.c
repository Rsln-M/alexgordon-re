// rea decompile_all
// name: FUN_004403d0
// address: 0x4403d0
// body: available
// range: 0x4403d0-0x4404eb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004403d0(void)

{
  int in_ECX;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  float local_10;
  float local_c;
  
  if (*(char *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x1419) == '\0') {
    local_20 = 0x40000000;
    local_1c = 0x40a00000;
    local_18 = 0x3f800000;
    local_14 = 0x40400000;
    DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
    local_10 = *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) +
               *(float *)(in_ECX + 0x1c8) * 0.5;
    local_c = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
              *(float *)(in_ECX + 0x1cc) * 0.5;
    FUN_0045d350(&local_10,*(int *)(in_ECX + 0x70),&local_18,&local_20,
                 *(undefined4 *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c),
                 *(undefined4 *)(in_ECX + 0x28),
                 ((float)*(int *)(*(int *)(in_ECX + 0x248) + 0x3c) * 3.1415927) / 180.0,
                 ((float)*(int *)(*(int *)(in_ECX + 0x248) + 0x40) * 3.1415927) / 180.0);
  }
  return;
}

