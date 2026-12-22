// rea decompile_all
// name: FUN_0041d8b0
// address: 0x41d8b0
// body: available
// range: 0x41d8b0-0x41da1b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0041d8b0(void)

{
  int in_EAX;
  int iVar1;
  
  if (((*(int *)(in_EAX + 0xee8) == 0) && (*(int *)(in_EAX + 0xeec) == 0)) &&
     (*(int *)(in_EAX + 0xee0) == 0)) {
    if (((*(char *)(in_EAX + 0x28e) == '\0') && (*(char *)(in_EAX + 0x22c) != '\0')) &&
       (*(float *)(in_EAX + 0x1d4) <= 0.0)) {
      return 0;
    }
    if ((*(char *)(in_EAX + 0xf04) != '\0') &&
       ((*(char *)(in_EAX + 0x28e) != '\0' || (*(char *)(in_EAX + 0x22a) == '\0')))) {
      *(undefined1 *)(in_EAX + 0xf04) = 0;
    }
    iVar1 = *(int *)(in_EAX + 0xef4);
    if (((iVar1 != 0) && (*(char *)(in_EAX + 0xef0) == '\0')) &&
       (*(short *)(*(int *)(iVar1 + 0x2c) + 4) == 0x455)) {
      if (*(char *)(in_EAX + 0x549) == '\0') {
        if ((((((*(ushort *)(iVar1 + 0x1f0) & 2) != 0) && ((*(ushort *)(iVar1 + 0x1f0) & 1) != 0))
             && ((*(int *)(in_EAX + 0xefc) == 0 ||
                 (*(int *)(*(int *)(in_EAX + 0xefc) + 4) != *(int *)(iVar1 + 4))))) &&
            (((*(char *)(in_EAX + 0x28e) == '\0' && ('\0' < *(char *)(in_EAX + 0x22a))) ||
             ((*(short *)(in_EAX + 0x288) != 0 &&
              ('\0' < (char)((0 < *(short *)(in_EAX + 0x288)) * '\x02' + -1))))))) &&
           (iVar1 = (**(code **)(**(int **)(iVar1 + 4) + 0x3c))(),
           *(uint *)(*(int *)(in_EAX + 0xef4) + 0x1ec) < *(int *)(iVar1 + 0x1d0) - 1U)) {
          return 1;
        }
      }
      else if ((*(byte *)(iVar1 + 0x1f0) & 2) == 0) {
        if ((0.0 < *(float *)(in_EAX + 0x1d4)) &&
           ((*(int *)(in_EAX + 0xefc) == 0 ||
            (*(int *)(*(int *)(in_EAX + 0xefc) + 4) != *(int *)(iVar1 + 4))))) {
          return 1;
        }
      }
      else if ((*(int *)(in_EAX + 0xefc) == 0) ||
              (*(int *)(*(int *)(in_EAX + 0xefc) + 4) != *(int *)(iVar1 + 4))) {
        return 1;
      }
    }
  }
  return 0;
}

