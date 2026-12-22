// rea decompile_all
// name: FUN_0041eff0
// address: 0x41eff0
// body: available
// range: 0x41eff0-0x41f0a2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_0041eff0(void)

{
  float fVar1;
  int iVar2;
  uint in_EAX;
  int in_ECX;
  
  if (((((*(int *)(in_ECX + 0xee8) != 0) || (*(int *)(in_ECX + 0xeec) != 0)) ||
       (*(int *)(in_ECX + 0xee0) != 0)) ||
      ((iVar2 = *(int *)(in_ECX + 0xef4), iVar2 == 0 || (*(char *)(in_ECX + 0xef0) != '\0')))) ||
     (in_EAX = *(uint *)(iVar2 + 0x2c), *(short *)(in_EAX + 4) == 0x455)) {
LAB_0041f0a0:
    return in_EAX & 0xffffff00;
  }
  if ((*(char *)(in_ECX + 0x28e) == '\0') && (*(char *)(in_ECX + 0x22c) != '\0')) {
    fVar1 = *(float *)(in_ECX + 0x1d4);
    in_EAX = CONCAT22((short)(in_EAX >> 0x10),
                      (ushort)(0.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                      (ushort)(fVar1 == 0.0) << 0xe);
    if (0.0 >= fVar1) goto LAB_0041f0a0;
  }
  if (*(char *)(in_ECX + 0x549) == '\0') {
    if ((*(int *)(in_ECX + 0xefc) == iVar2) ||
       (((*(char *)(in_ECX + 0x28e) != '\0' || (*(char *)(in_ECX + 0x22a) < '\x01')) &&
        ((*(short *)(in_ECX + 0x288) == 0 ||
         (in_EAX = (uint)(0 < *(short *)(in_ECX + 0x288)) * 2 - 1, (char)in_EAX < '\x01'))))))
    goto LAB_0041f0a0;
  }
  else if (*(int *)(in_ECX + 0xefc) == iVar2) goto LAB_0041f0a0;
  return CONCAT31((int3)(in_EAX >> 8),1);
}

