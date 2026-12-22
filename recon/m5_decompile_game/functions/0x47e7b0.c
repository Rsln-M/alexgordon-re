// rea decompile_all
// name: FUN_0047e7b0
// address: 0x47e7b0
// body: available
// range: 0x47e7b0-0x47e82f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047e7b0(undefined4 *param_1,undefined4 param_2,undefined4 *param_3,undefined4 *param_4,
                 undefined4 *param_5,undefined4 param_6)

{
  undefined4 uVar1;
  undefined4 *in_EAX;
  int iVar2;
  undefined4 *unaff_EBX;
  undefined4 *puVar3;
  
  in_EAX[1] = 0;
  *(undefined2 *)((int)in_EAX + 10) = 0;
  *(undefined2 *)(in_EAX + 2) = 0;
  *(undefined2 *)((int)in_EAX + 0xe) = 0;
  *(undefined2 *)(in_EAX + 3) = 0;
  *(undefined2 *)((int)in_EAX + 0x12) = 0;
  *(undefined2 *)(in_EAX + 4) = 0;
  *(undefined2 *)((int)in_EAX + 0x16) = 0;
  *(undefined2 *)(in_EAX + 5) = 0;
  *(undefined2 *)((int)in_EAX + 2) = 0;
  *(undefined2 *)in_EAX = 0;
  puVar3 = in_EAX;
  for (iVar2 = 7; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar3 = *param_1;
    param_1 = param_1 + 1;
    puVar3 = puVar3 + 1;
  }
  in_EAX[0xd] = param_2;
  in_EAX[7] = *param_5;
  in_EAX[8] = param_5[1];
  in_EAX[9] = *unaff_EBX;
  in_EAX[10] = unaff_EBX[1];
  in_EAX[0xb] = *param_3;
  uVar1 = *param_4;
  in_EAX[0xe] = 0;
  in_EAX[0xc] = uVar1;
  in_EAX[0xf] = param_6;
  return;
}

