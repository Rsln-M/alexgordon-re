// rea decompile_all
// name: FUN_0045e5f0
// address: 0x45e5f0
// body: available
// range: 0x45e5f0-0x45e715 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0045e5f0(undefined4 param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  int in_EAX;
  float *unaff_EDI;
  
  FUN_0045e720(param_1);
  fVar4 = *(float *)(in_EAX + 0x34) * *(float *)(in_EAX + 0x34);
  fVar5 = fVar4 * *(float *)(in_EAX + 0x34);
  fVar7 = (1.0 - fVar4 * 2.5) + fVar5 * 1.5;
  fVar1 = *(float *)(in_EAX + 0x1c);
  fVar3 = *(float *)(in_EAX + 0x34) * 0.5;
  fVar8 = ((fVar4 + fVar4) - fVar5 * 1.5) + fVar3;
  fVar2 = *(float *)(in_EAX + 0x24);
  fVar6 = (fVar4 - fVar3) - fVar5 * 0.5;
  fVar3 = *(float *)(in_EAX + 0x14);
  fVar5 = (fVar5 - fVar4) * 0.5;
  fVar4 = *(float *)(in_EAX + 0x2c);
  *unaff_EDI = fVar5 * *(float *)(in_EAX + 0x28) + fVar6 * *(float *)(in_EAX + 0x10) +
               fVar8 * *(float *)(in_EAX + 0x20) + fVar7 * *(float *)(in_EAX + 0x18);
  unaff_EDI[1] = fVar5 * fVar4 + fVar6 * fVar3 + fVar8 * fVar2 + fVar7 * fVar1;
  return;
}

