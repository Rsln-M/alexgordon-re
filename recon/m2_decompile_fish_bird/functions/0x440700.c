// rea decompile_all
// name: FUN_00440700
// address: 0x440700
// body: available
// range: 0x440700-0x440940 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00440700(float param_1,float param_2,float param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  uint uVar6;
  float *in_ECX;
  float *in_EDX;
  int unaff_ESI;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_20;
  float local_c;
  
  fVar1 = *in_EDX * *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0x1c4) * in_EDX[1];
  fVar2 = *(float *)(unaff_ESI + 0x1c8) + *(float *)(unaff_ESI + 0x1c0);
  fVar3 = *(float *)(unaff_ESI + 0x1cc) + *(float *)(unaff_ESI + 0x1c4);
  fVar4 = in_EDX[1] * fVar3 + *in_EDX * fVar2;
  if (fVar4 < fVar1) {
    fVar4 = fVar1;
  }
  fVar1 = *in_ECX * *(float *)(unaff_ESI + 0x1c0) + *(float *)(unaff_ESI + 0x1c4) * in_ECX[1];
  fVar2 = fVar3 * in_ECX[1] + *in_ECX * fVar2;
  if (fVar2 < fVar1) {
    fVar2 = fVar1;
  }
  local_30 = fVar2 * *in_ECX + *(float *)(unaff_ESI + 0xc);
  local_2c = *(float *)(unaff_ESI + 0x10) + fVar2 * in_ECX[1];
  fVar1 = local_30 + param_2 * *in_EDX + fVar4 * *in_EDX;
  fVar2 = local_2c + param_2 * in_EDX[1] + fVar4 * in_EDX[1];
  local_38 = param_1 * *in_ECX;
  local_34 = param_1 * in_ECX[1];
  local_40 = local_30 + 1.0;
  local_3c = local_2c + 1.0;
  cVar5 = FUN_0043b5b0(&local_40,&local_38,0x62);
  local_30 = fVar1 + 1.0;
  local_2c = fVar2 + 1.0;
  uVar6 = FUN_0043b5b0(&local_30,&local_38,0x62);
  if ((cVar5 != '\0') && ((char)uVar6 != '\0')) {
    fVar1 = ABS(local_20 - local_c);
    uVar6 = CONCAT22((short)(uVar6 >> 0x10),
                     (ushort)(param_3 < fVar1) << 8 | (ushort)(NAN(param_3) || NAN(fVar1)) << 10 |
                     (ushort)(param_3 == fVar1) << 0xe);
    if (param_3 >= fVar1) {
      return CONCAT31((int3)(uVar6 >> 8),1);
    }
  }
  return uVar6 & 0xffffff00;
}

