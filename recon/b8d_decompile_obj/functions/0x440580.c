// rea decompile_all
// name: FUN_00440580
// address: 0x440580
// body: available
// range: 0x440580-0x4406fb inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


bool FUN_00440580(float param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  char cVar8;
  int in_ECX;
  float *in_EDX;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  
  fVar2 = -in_EDX[1];
  fVar1 = *in_EDX;
  fVar3 = fVar1 * *(float *)(in_ECX + 0x1c4) + fVar2 * *(float *)(in_ECX + 0x1c0);
  fVar5 = *(float *)(in_ECX + 0x1c8) + *(float *)(in_ECX + 0x1c0);
  fVar6 = *(float *)(in_ECX + 0x1cc) + *(float *)(in_ECX + 0x1c4);
  fVar4 = fVar5 * fVar2 + fVar6 * fVar1;
  fVar7 = *(float *)(in_ECX + 0x1c0) * *in_EDX + *(float *)(in_ECX + 0x1c4) * in_EDX[1];
  fVar5 = fVar6 * in_EDX[1] + *in_EDX * fVar5;
  if (fVar5 < fVar7) {
    fVar5 = fVar7;
  }
  local_1c = *(float *)(in_ECX + 0xc) + fVar5 * *in_EDX;
  local_18 = *(float *)(in_ECX + 0x10) + fVar5 * in_EDX[1];
  local_2c = param_1 * *in_EDX;
  local_28 = param_1 * in_EDX[1];
  local_24 = local_1c + fVar4 * fVar2;
  local_20 = local_18 + fVar4 * fVar1;
  local_1c = fVar3 * fVar2 + local_1c;
  local_18 = local_18 + fVar1 * fVar3;
  cVar8 = FUN_0043b5b0(&local_24,&local_2c,0x62);
  return cVar8 == '\0';
}

