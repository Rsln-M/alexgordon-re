// rea decompile_all
// name: FUN_0047e960
// address: 0x47e960
// body: available
// range: 0x47e960-0x47ea25 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e960(undefined4 *param_1,undefined4 *param_2,undefined4 param_3,undefined4 param_4)

{
  ushort uVar1;
  ushort *in_EAX;
  undefined4 *in_ECX;
  undefined4 *in_EDX;
  undefined4 *unaff_EDI;
  
  in_ECX[3] = *param_1;
  in_ECX[4] = param_1[1];
  in_ECX[5] = *in_EDX;
  in_ECX[6] = in_EDX[1];
  in_ECX[0xc] = 0;
  in_ECX[0xd] = 0;
  in_ECX[7] = in_EAX;
  if (in_EAX != (ushort *)0x0) {
    uVar1 = in_EAX[1];
    in_ECX[9] = (uint)*in_EAX << 10;
    if ((int)ROUND((float)in_ECX[0x10] * (float)uVar1) < 1) {
      in_ECX[10] = 0;
    }
    else {
      in_ECX[10] = (int)in_ECX[9] / (int)ROUND((float)in_ECX[0x10] * (float)uVar1);
    }
  }
  if (in_ECX[7] != 0) {
    *(undefined1 *)(in_ECX + 0xb) = 4;
    in_ECX[0xc] = 0;
    in_ECX[0xd] = 0;
    if (*(char *)(in_ECX[7] + 0x18) == '\0') {
      in_ECX[8] = 0;
    }
    else {
      *(undefined1 *)(in_ECX + 0xb) = 6;
      in_ECX[8] = in_ECX[9] + -1;
    }
    *(byte *)(in_ECX + 0xb) = *(byte *)(in_ECX + 0xb) | 1;
  }
  in_ECX[0x11] = *param_2;
  in_ECX[0x12] = param_2[1];
  in_ECX[0x13] = param_3;
  in_ECX[0x14] = *unaff_EDI;
  in_ECX[0x15] = unaff_EDI[1];
  *in_ECX = 0;
  in_ECX[1] = 0;
  in_ECX[0x16] = param_4;
  return;
}

