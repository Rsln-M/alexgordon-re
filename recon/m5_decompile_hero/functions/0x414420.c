// rea decompile_all
// name: FUN_00414420
// address: 0x414420
// body: available
// range: 0x414420-0x41453c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00414420(void)

{
  byte bVar1;
  int in_ECX;
  
  *(char *)(in_ECX + 0x54c) = *(char *)(in_ECX + 0x549);
  if (*(char *)(in_ECX + 0x549) == '\0') {
    if (6 < *(uint *)(in_ECX + 0x530)) {
      *(undefined1 *)(in_ECX + 0x549) = 1;
    }
  }
  else if (*(int *)(in_ECX + 0x530) == 0) {
    *(undefined1 *)(in_ECX + 0x549) = 0;
  }
  if (*(char *)(in_ECX + 0x548) == '\0') {
    if ((*(char *)(in_ECX + 0x549) == '\0') && (0.6 < *(float *)(in_ECX + 0x1d4))) {
      *(int *)(in_ECX + 0x544) = *(int *)(in_ECX + 0x544) + 1;
      if (*(int *)(in_ECX + 0x544) < 0xb) goto LAB_004144ed;
      *(undefined1 *)(in_ECX + 0x548) = 1;
    }
  }
  else {
    if (*(char *)(in_ECX + 0x549) == '\0') {
      if ((*(int *)(in_ECX + 0x574) == 0) && (1.0 <= ABS(*(float *)(in_ECX + 0x1d0)))) {
        if (100.0 <= *(float *)(in_ECX + 0x1d4)) goto LAB_004144ed;
        goto LAB_004144d2;
      }
    }
    else {
LAB_004144d2:
      *(int *)(in_ECX + 0x544) = *(int *)(in_ECX + 0x544) + 1;
      if (*(int *)(in_ECX + 0x544) < 6) goto LAB_004144ed;
    }
    *(undefined1 *)(in_ECX + 0x548) = 0;
  }
  *(undefined4 *)(in_ECX + 0x544) = 0;
LAB_004144ed:
  *(undefined1 *)(in_ECX + 0x550) = *(undefined1 *)(in_ECX + 0x54f);
  bVar1 = *(byte *)(*(int *)(in_ECX + 0x70) + 0x178);
  if (((bVar1 & 2) != 0) &&
     (((bVar1 & 1) == 0 ||
      (0.0 < *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x1cc)))))
  {
    *(undefined1 *)(in_ECX + 0x54f) = 1;
    return;
  }
  *(undefined1 *)(in_ECX + 0x54f) = 0;
  return;
}

