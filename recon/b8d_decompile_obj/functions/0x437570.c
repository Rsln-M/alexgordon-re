// rea decompile_all
// name: FUN_00437570
// address: 0x437570
// body: available
// range: 0x437570-0x4376d5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00437570(int *param_1,undefined4 *param_2,undefined4 *param_3,undefined4 *param_4,
                 undefined4 *param_5,undefined4 *param_6)

{
  int iVar1;
  int iVar2;
  int in_EAX;
  undefined4 *in_ECX;
  undefined4 *in_EDX;
  undefined4 *unaff_ESI;
  
  iVar1 = *param_1 * 0x3c;
  *(undefined4 *)(iVar1 + *(int *)(in_EAX + 0xc)) = *param_2;
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 4 + iVar1) = param_2[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 8 + iVar1) = *unaff_ESI;
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0xc + iVar1) = unaff_ESI[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x10 + iVar1) = 0;
  *(undefined4 *)(iVar1 + 0x14 + *(int *)(in_EAX + 0xc)) = *param_3;
  *(undefined4 *)(iVar1 + 0x18 + *(int *)(in_EAX + 0xc)) = param_3[1];
  *(undefined4 *)(iVar1 + 0x1c + *(int *)(in_EAX + 0xc)) = *param_5;
  *(undefined4 *)(iVar1 + 0x20 + *(int *)(in_EAX + 0xc)) = param_5[1];
  *(undefined4 *)(iVar1 + 0x24 + *(int *)(in_EAX + 0xc)) = 0;
  *(undefined4 *)(iVar1 + 0x28 + *(int *)(in_EAX + 0xc)) = *in_ECX;
  *(undefined4 *)(iVar1 + 0x2c + *(int *)(in_EAX + 0xc)) = in_ECX[1];
  *(undefined4 *)(iVar1 + 0x30 + *(int *)(in_EAX + 0xc)) = *in_EDX;
  *(undefined4 *)(iVar1 + 0x34 + *(int *)(in_EAX + 0xc)) = in_EDX[1];
  *(undefined4 *)(iVar1 + 0x38 + *(int *)(in_EAX + 0xc)) = 0;
  iVar1 = *param_1;
  iVar2 = (iVar1 + 1) * 0x3c;
  *(undefined4 *)(iVar2 + *(int *)(in_EAX + 0xc)) = *in_ECX;
  *(undefined4 *)(iVar2 + 4 + *(int *)(in_EAX + 0xc)) = in_ECX[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 8 + iVar2) = *in_EDX;
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0xc + iVar2) = in_EDX[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x10 + iVar2) = 0;
  *(undefined4 *)(iVar2 + 0x14 + *(int *)(in_EAX + 0xc)) = *param_4;
  *(undefined4 *)(iVar2 + 0x18 + *(int *)(in_EAX + 0xc)) = param_4[1];
  *(undefined4 *)(iVar2 + 0x1c + *(int *)(in_EAX + 0xc)) = *param_6;
  *(undefined4 *)(iVar2 + 0x20 + *(int *)(in_EAX + 0xc)) = param_6[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x24 + iVar2) = 0;
  *(undefined4 *)(iVar2 + 0x28 + *(int *)(in_EAX + 0xc)) = *param_2;
  *(undefined4 *)(iVar2 + 0x2c + *(int *)(in_EAX + 0xc)) = param_2[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x30 + iVar2) = *unaff_ESI;
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x34 + iVar2) = unaff_ESI[1];
  *(undefined4 *)(*(int *)(in_EAX + 0xc) + 0x38 + iVar2) = 0;
  *param_1 = iVar1 + 2;
  return;
}

