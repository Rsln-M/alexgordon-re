// rea decompile_all
// name: FUN_0041da50
// address: 0x41da50
// body: available
// range: 0x41da50-0x41dc6b inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4 FUN_0041da50(void)

{
  ushort uVar1;
  char cVar2;
  int in_EAX;
  float10 fVar3;
  
  if (*(int *)(in_EAX + 0xee8) != 0) {
    return 1;
  }
  if (*(int *)(in_EAX + 0xeec) != 0) {
    return 1;
  }
  if (*(int *)(in_EAX + 0xee0) != 0) {
    return 1;
  }
  if (*(char *)(in_EAX + 0x28e) == '\0') {
    if ((*(char *)(in_EAX + 0x22c) != *(char *)(in_EAX + 0x22d)) &&
       (*(char *)(in_EAX + 0x22c) != '\0')) {
      if ((*(byte *)(*(int *)(in_EAX + 0xef4) + 0x1f0) & 2) == 0) {
        if (*(short *)(in_EAX + 0x10a2) < 1) {
          FUN_0041bed0();
          return 1;
        }
        return 1;
      }
      if ((*(short *)(in_EAX + 0x288) == 0) ||
         ((char)((0 < *(short *)(in_EAX + 0x288)) * '\x02' + -1) < '\x01')) {
        FUN_0041da20();
        FUN_0041bed0();
        return 1;
      }
      return 1;
    }
    if ((*(char *)(in_EAX + 0x28e) == '\0') &&
       (*(char *)(in_EAX + 0x22e) != *(char *)(in_EAX + 0x22f))) {
      return 1;
    }
  }
  uVar1 = *(ushort *)(*(int *)(in_EAX + 0xef4) + 0x1f0);
  if ((uVar1 & 2) == 0) {
    if (*(char *)(in_EAX + 0x28e) == '\0') {
      cVar2 = *(char *)(in_EAX + 0x22a);
    }
    else {
      cVar2 = '\0';
    }
    if ((((cVar2 != *(char *)(in_EAX + 0x22b)) && (*(char *)(in_EAX + 0x28e) == '\0')) &&
        (*(char *)(in_EAX + 0x22a) != '\0')) && (*(char *)(in_EAX + 0x28e) == '\0')) {
      if ('\0' < *(char *)(in_EAX + 0x22a)) {
        return 1;
      }
      if ((*(char *)(in_EAX + 0x28e) == '\0') && (*(char *)(in_EAX + 0x22a) < '\0'))
      goto LAB_0041dbd5;
    }
  }
  if (((((uVar1 & 2) == 0) || (((uVar1 & 1) == 0 || (*(char *)(in_EAX + 0x28e) != '\0')))) ||
      (*(char *)(in_EAX + 0x28b) == *(char *)(in_EAX + 0x28c))) ||
     (*(char *)(in_EAX + 0x28b) == '\0')) {
    return 0;
  }
  if ((*(char *)(in_EAX + 0x28e) != '\0') || (-1 < *(char *)(in_EAX + 0x22a))) {
    fVar3 = (float10)FUN_0041da20();
    *(float *)(in_EAX + 0x1d0) = (float)(fVar3 + (float10)*(float *)(in_EAX + 0x1d0));
    return 1;
  }
  FUN_0041da20();
LAB_0041dbd5:
  FUN_0041bed0();
  return 1;
}

