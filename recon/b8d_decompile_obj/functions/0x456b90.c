// rea decompile_all
// name: FUN_00456b90
// address: 0x456b90
// body: available
// range: 0x456b90-0x456f0f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00456b90(void)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  int in_ECX;
  int iVar7;
  float10 fVar8;
  float local_24;
  
  *(int *)(in_ECX + 0x2c4) = *(int *)(in_ECX + 0x2c4) + 10;
  fVar8 = (float10)FUN_005dedd0();
  pfVar1 = (float *)(in_ECX + 700);
  fVar2 = (float)fVar8 * 0.05 + 0.5;
  *pfVar1 = fVar2;
  *(float *)(in_ECX + 0x2c0) = fVar2;
  if (*(int *)(in_ECX + 0x2cc) == 0) {
    *(float *)(in_ECX + 0x1d4) = *(float *)(in_ECX + 0x1d4) - 0.005;
    if (*(uint *)(in_ECX + 0x2d0) <= *(uint *)(in_ECX + 0x2c4)) goto LAB_00456cfe;
    fVar8 = (float10)FUN_005dedd0();
    fVar2 = (float)fVar8;
    fVar3 = fVar2 * *pfVar1;
  }
  else {
    if (199 < (uint)(*(int *)(in_ECX + 0x2c4) - *(int *)(in_ECX + 0x2cc))) {
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      return;
    }
    fVar8 = (float10)FUN_005dedd0();
    fVar2 = 1.0 - (float)fVar8;
    fVar3 = fVar2 * *pfVar1;
  }
  *pfVar1 = fVar3;
  *(float *)(in_ECX + 0x2c0) = fVar2 * *(float *)(in_ECX + 0x2c0);
LAB_00456cfe:
  if (0 < *(int *)(in_ECX + 0x1e4)) {
    iVar6 = *(int *)(in_ECX + 0x1e4) + -1;
    *(int *)(in_ECX + 0x1e4) = iVar6;
    fVar8 = (float10)FUN_005dedd0();
    fVar2 = ((float)fVar8 * 0.1 * (float)iVar6) / 200.0;
    *pfVar1 = *pfVar1 * (fVar2 + 1.0);
    *(float *)(in_ECX + 0x2c0) = (1.0 - fVar2) * *(float *)(in_ECX + 0x2c0);
  }
  sVar4 = FUN_004d4db0();
  sVar5 = FUN_004d4da0();
  iVar6 = (int)sVar4;
  iVar7 = (int)sVar5;
  *(float *)(in_ECX + 0x1c) = (float)(int)ROUND((float)iVar6 * *pfVar1);
  fVar2 = (float)(int)ROUND((float)iVar7 * *(float *)(in_ECX + 0x2c0));
  *(float *)(in_ECX + 0x20) = fVar2;
  *(float *)(in_ECX + 0x14) = *(float *)(in_ECX + 0x1c) * -0.5;
  *(float *)(in_ECX + 0x18) = fVar2 * -0.5;
  *(float *)(in_ECX + 0x1c8) = (float)(int)ROUND(*pfVar1 * (float)iVar6 * 0.6);
  *(float *)(in_ECX + 0x1cc) = (float)(int)ROUND(*(float *)(in_ECX + 0x2c0) * (float)iVar7 * 0.6);
  *(float *)(in_ECX + 0x1c0) = (float)-(int)ROUND(*pfVar1 * (float)iVar6 * 0.6 * 0.5);
  *(float *)(in_ECX + 0x1c4) =
       (float)-(int)ROUND(*(float *)(in_ECX + 0x2c0) * (float)iVar7 * 0.6 * 0.5);
  fVar8 = (float10)FUN_005deb4a();
  local_24 = (float)fVar8;
  iVar6 = 5;
  *(float *)(in_ECX + 0x2b0) = local_24;
  do {
    FUN_00457150(local_24);
    local_24 = local_24 + 1.2566371;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  return;
}

