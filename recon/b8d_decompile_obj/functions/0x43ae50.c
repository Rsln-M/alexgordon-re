// rea decompile_all
// name: FUN_0043ae50
// address: 0x43ae50
// body: available
// range: 0x43ae50-0x43b02c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043ae50(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float *pfVar6;
  char cVar7;
  int unaff_ESI;
  float *unaff_EDI;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  undefined4 local_14;
  undefined4 local_10;
  float local_c;
  float local_8;
  
  if ((((uint)unaff_EDI[5] & 1) == 0) &&
     ((*(char *)(unaff_ESI + 0x38) != '\0' || (*(float *)(unaff_ESI + 0x1c) <= -0.0001)))) {
    return;
  }
  fVar1 = *unaff_EDI;
  if (unaff_EDI[2] <= fVar1) {
    local_24 = unaff_EDI[2];
    fVar2 = *unaff_EDI;
  }
  else {
    local_24 = *unaff_EDI;
    fVar2 = unaff_EDI[2];
  }
  fVar3 = unaff_EDI[1];
  if (unaff_EDI[3] <= fVar3) {
    local_20 = unaff_EDI[3];
    fVar4 = unaff_EDI[1];
  }
  else {
    local_20 = unaff_EDI[1];
    fVar4 = unaff_EDI[3];
  }
  fVar5 = *(float *)(unaff_ESI + 0x20);
  if ((NAN(local_24) || NAN(fVar5)) || local_24 < fVar5 == (local_24 == fVar5)) {
    if (*(float *)(unaff_ESI + 0x28) < local_24) {
      return;
    }
  }
  else if (fVar2 < fVar5) {
    return;
  }
  fVar2 = *(float *)(unaff_ESI + 0x24);
  if ((NAN(local_20) || NAN(fVar2)) || local_20 < fVar2 == (local_20 == fVar2)) {
    if (*(float *)(unaff_ESI + 0x2c) < local_20) {
      return;
    }
  }
  else if (fVar4 < fVar2) {
    return;
  }
  local_14 = 0;
  local_10 = 0;
  local_1c = unaff_EDI[2] - fVar1;
  local_18 = unaff_EDI[3] - fVar3;
  local_24 = *(float *)(unaff_ESI + 0x10) - fVar1;
  local_20 = *(float *)(unaff_ESI + 0x14) - fVar3;
  local_28 = 1.0;
  local_c = local_1c;
  local_8 = local_18;
  cVar7 = FUN_00438520(&local_14,(float *)(unaff_ESI + 0x18),&local_1c,&local_28);
  if ((((cVar7 == '\0') || (*(float *)(*(int *)(unaff_ESI + 0x30) + 8) <= local_28)) ||
      (0.0 <= *(float *)(unaff_ESI + 0x18) * local_1c + *(float *)(unaff_ESI + 0x1c) * local_18)) &&
     (*(char *)(unaff_ESI + 0x39) == '\0')) {
    return;
  }
  *(float *)(*(int *)(unaff_ESI + 0x30) + 8) = local_28;
  pfVar6 = *(float **)(unaff_ESI + 0x30);
  *pfVar6 = local_1c;
  pfVar6[1] = local_18;
  *(float **)(*(int *)(unaff_ESI + 0x30) + 0x10) = unaff_EDI;
  *(undefined4 *)(*(int *)(unaff_ESI + 0x30) + 0xc) = 0;
  return;
}

