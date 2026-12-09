// rea decompile_all
// name: FUN_0042b1d0
// address: 0x42b1d0
// body: available
// range: 0x42b1d0-0x42b2c8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0042b1d0(void)

{
  int iVar1;
  int iVar2;
  float fVar3;
  uint *in_ECX;
  uint uVar4;
  float *pfVar5;
  int iVar6;
  
  in_ECX[0xc] = 0;
  uVar4 = 0;
  in_ECX[0xd] = 0;
  if (*in_ECX != 0) {
    iVar6 = 0;
    do {
      iVar1 = iVar6 + 0x14;
      iVar2 = iVar6 + in_ECX[1];
      uVar4 = uVar4 + 1;
      iVar6 = iVar6 + 0x3c;
      in_ECX[0xc] = (uint)((float)in_ECX[0xc] + *(float *)(iVar1 + in_ECX[1]));
      in_ECX[0xd] = (uint)(*(float *)(iVar2 + 0x18) + (float)in_ECX[0xd]);
    } while (uVar4 < *in_ECX);
  }
  fVar3 = (float)(int)*in_ECX;
  if ((int)*in_ECX < 0) {
    fVar3 = fVar3 + 4.2949673e+09;
  }
  if (fVar3 == 0.0) {
    fVar3 = 0.0001;
  }
  else {
    fVar3 = 1.0 / fVar3;
  }
  uVar4 = 0;
  in_ECX[0xc] = (uint)(fVar3 * (float)in_ECX[0xc]);
  in_ECX[0xd] = (uint)(fVar3 * (float)in_ECX[0xd]);
  in_ECX[0xe] = 0;
  if (*in_ECX != 0) {
    pfVar5 = (float *)(in_ECX[1] + 0x14);
    do {
      fVar3 = ((float)in_ECX[0xc] - *pfVar5) * ((float)in_ECX[0xc] - *pfVar5) +
              ((float)in_ECX[0xd] - pfVar5[1]) * ((float)in_ECX[0xd] - pfVar5[1]);
      if ((float)in_ECX[0xe] < fVar3) {
        in_ECX[0xe] = (uint)fVar3;
      }
      uVar4 = uVar4 + 1;
      pfVar5 = pfVar5 + 0xf;
    } while (uVar4 < *in_ECX);
  }
  return;
}

