// rea decompile_all
// name: FUN_0041cb70
// address: 0x41cb70
// body: available
// range: 0x41cb70-0x41cc1c inclusive
// range: 0x41cc20-0x41ccd6 inclusive
// range: 0x41cce0-0x41cd8a inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0041cb70(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int in_ECX;
  byte bVar8;
  int iVar9;
  float *pfVar10;
  float local_38;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  fVar1 = *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc);
  bVar8 = *(byte *)(*(int *)(in_ECX + 0x70) + 0x178) & 1;
  local_38 = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10);
  fVar2 = *(float *)(in_ECX + 0x1c8) + fVar1;
  fVar3 = local_38 + *(float *)(in_ECX + 0x1cc);
  if ((bVar8 != 0) && (fVar3 < 32.0)) {
    return;
  }
  if ((bVar8 != 0) && (local_38 < 32.0)) {
    local_38 = 32.0;
  }
  if (100U - *(int *)(in_ECX + 0xec0) < 0x32) {
    pfVar10 = (float *)(in_ECX + 0xbfc);
    iVar9 = 3;
    do {
      fVar6 = fVar1;
      fVar7 = fVar2;
      if (fVar1 < fVar2) {
        fVar6 = fVar2;
        fVar7 = fVar1;
      }
      fVar4 = fVar3;
      fVar5 = local_38;
      if (fVar3 <= local_38) {
        fVar4 = local_38;
        fVar5 = fVar3;
      }
      pfVar10[-4] = 2.8026e-45;
      pfVar10[-3] = fVar7;
      pfVar10[-2] = fVar5;
      pfVar10[-1] = fVar6;
      *pfVar10 = fVar4;
      pfVar10[1] = local_18;
      pfVar10[2] = local_14;
      pfVar10[3] = local_10;
      pfVar10[4] = local_c;
      pfVar10[5] = local_8;
      pfVar10[6] = local_4;
      FUN_00432280();
      pfVar10 = pfVar10 + 0x42;
      iVar9 = iVar9 + -1;
    } while (iVar9 != 0);
    return;
  }
  pfVar10 = (float *)(in_ECX + 0x7dc);
  iVar9 = 2;
  do {
    fVar6 = fVar2;
    fVar7 = fVar1;
    if (fVar1 < fVar2) {
      fVar6 = fVar1;
      fVar7 = fVar2;
    }
    fVar4 = local_38;
    fVar5 = fVar3;
    if (fVar3 <= local_38) {
      fVar4 = fVar3;
      fVar5 = local_38;
    }
    pfVar10[-4] = 2.8026e-45;
    pfVar10[-3] = fVar6;
    pfVar10[-2] = fVar4;
    pfVar10[-1] = fVar7;
    *pfVar10 = fVar5;
    pfVar10[1] = local_18;
    pfVar10[2] = local_14;
    pfVar10[3] = local_10;
    pfVar10[4] = local_c;
    pfVar10[5] = local_8;
    pfVar10[6] = local_4;
    FUN_00432280();
    pfVar10 = pfVar10 + 0x42;
    iVar9 = iVar9 + -1;
  } while (iVar9 != 0);
  return;
}

