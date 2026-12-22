// rea decompile_all
// name: FUN_00439780
// address: 0x439780
// body: available
// range: 0x439780-0x439958 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439780(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  byte bVar4;
  char cVar5;
  int in_EAX;
  float *unaff_ESI;
  undefined4 local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  
  if ((*(byte *)(unaff_ESI + 5) & 1) == 0) {
    bVar4 = *(byte *)(in_EAX + 100) & 0x40;
  }
  else {
    bVar4 = *(byte *)(in_EAX + 100) & 0x20;
  }
  if (bVar4 != 0) {
    fVar1 = *unaff_ESI;
    if (unaff_ESI[2] <= fVar1) {
      local_28 = unaff_ESI[2];
      local_20 = *unaff_ESI;
    }
    else {
      local_28 = *unaff_ESI;
      local_20 = unaff_ESI[2];
    }
    fVar2 = unaff_ESI[1];
    if (unaff_ESI[3] <= fVar2) {
      local_24 = unaff_ESI[3];
      local_1c = unaff_ESI[1];
    }
    else {
      local_24 = unaff_ESI[1];
      local_1c = unaff_ESI[3];
    }
    fVar3 = *(float *)(in_EAX + 0x50);
    if ((NAN(local_28) || NAN(fVar3)) || local_28 < fVar3 == (local_28 == fVar3)) {
      if (*(float *)(in_EAX + 0x58) <= local_28) {
        return;
      }
    }
    else if (local_20 <= fVar3) {
      return;
    }
    fVar3 = *(float *)(in_EAX + 0x54);
    if ((NAN(local_24) || NAN(fVar3)) || local_24 < fVar3 == (local_24 == fVar3)) {
      if (*(float *)(in_EAX + 0x5c) <= local_24) {
        return;
      }
    }
    else if (local_1c <= fVar3) {
      return;
    }
    local_18 = 0.0;
    local_14 = 0.0;
    local_10 = unaff_ESI[2] - fVar1;
    local_c = unaff_ESI[3] - fVar2;
    local_28 = *(float *)(in_EAX + 0x40) - fVar1;
    local_24 = *(float *)(in_EAX + 0x44) - fVar2;
    local_2c = 0x3f800000;
    if ((*(byte *)(unaff_ESI + 5) & 1) == 0) {
      if (*(float *)(in_EAX + 0x4c) <= -0.0001) {
        return;
      }
      cVar5 = FUN_00438770(&local_18,in_EAX + 0x48,&local_20,&local_2c);
    }
    else {
      cVar5 = FUN_004389c0();
    }
    if (cVar5 != '\0') {
      local_18 = local_20;
      local_c = 0.0;
      local_14 = local_1c;
      local_10 = (float)local_2c;
      FUN_0043ac00();
      return;
    }
  }
  return;
}

