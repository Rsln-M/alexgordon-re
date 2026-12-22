// rea decompile_all
// name: FUN_00437e60
// address: 0x437e60
// body: available
// range: 0x437e60-0x438331 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00437e60(void)

{
  float fVar1;
  float fVar2;
  char *in_EAX;
  int iVar3;
  float *unaff_EBX;
  float *unaff_EDI;
  float10 fVar4;
  float local_18;
  float local_14;
  undefined8 local_10;
  
  if (*in_EAX == '\0') {
    local_18 = *(float *)(in_EAX + 0x14) - *(float *)(in_EAX + 0xc);
    local_14 = *(float *)(in_EAX + 0x18) - *(float *)(in_EAX + 0x10);
    if (*(int *)(in_EAX + 0x1c) != 0) {
      local_18 = 0.0;
    }
    if (*(int *)(in_EAX + 0x20) != 0) {
      local_14 = 0.0;
    }
    fVar4 = (float10)FUN_00403e30(local_18 * local_18 + local_14 * local_14);
    local_10._0_4_ = local_18;
    local_10._4_4_ = local_14;
    if (10.0 < (float)fVar4) {
      local_10._4_4_ = 10.0 / (float)fVar4;
      local_10._0_4_ = local_10._4_4_ * local_18;
      local_10._4_4_ = local_14 * local_10._4_4_;
    }
    *(float *)(in_EAX + 0x24) = (float)local_10 * 0.008 + *(float *)(in_EAX + 0x24);
    *(float *)(in_EAX + 0x28) = local_10._4_4_ * 0.01 + *(float *)(in_EAX + 0x28);
    fVar4 = (float10)FUN_00403e30(*(float *)(in_EAX + 0x24) * *(float *)(in_EAX + 0x24) +
                                  *(float *)(in_EAX + 0x28) * *(float *)(in_EAX + 0x28));
    if (5.0 < (float)fVar4) {
      fVar1 = 5.0 / (float)fVar4;
      *(float *)(in_EAX + 0x24) = fVar1 * *(float *)(in_EAX + 0x24);
      *(float *)(in_EAX + 0x28) = fVar1 * *(float *)(in_EAX + 0x28);
    }
    *(float *)(in_EAX + 0xc) = *(float *)(in_EAX + 0x24) + *(float *)(in_EAX + 0xc);
    *(float *)(in_EAX + 0x10) = *(float *)(in_EAX + 0x28) + *(float *)(in_EAX + 0x10);
    if (50.0 <= ABS(local_18)) {
      fVar1 = *(float *)(in_EAX + 0x24) * 0.9;
    }
    else {
      fVar1 = ((ABS(local_18) * 0.19999999) / 50.0 + 0.7) * *(float *)(in_EAX + 0x24);
    }
    *(float *)(in_EAX + 0x24) = fVar1;
    if (50.0 <= ABS(local_14)) {
      fVar1 = 0.9;
    }
    else {
      fVar1 = (ABS(local_14) * 0.19999999) / 50.0 + 0.7;
    }
    *(float *)(in_EAX + 0x28) = fVar1 * *(float *)(in_EAX + 0x28);
    fVar1 = *unaff_EBX - *(float *)(in_EAX + 4);
    fVar2 = unaff_EBX[1] - *(float *)(in_EAX + 8);
    if (-30.0 <= fVar1) {
      if (30.0 < fVar1) {
        if (fVar1 <= 130.0) {
          fVar4 = (float10)FUN_005de620();
          *(float *)(in_EAX + 4) = (float)fVar4 * (fVar1 - 30.0) + *(float *)(in_EAX + 4);
        }
        else {
          *(float *)(in_EAX + 4) = (fVar1 - 130.0) + *(float *)(in_EAX + 4);
        }
      }
    }
    else if (-130.0 <= fVar1) {
      fVar4 = (float10)FUN_005de620();
      *(float *)(in_EAX + 4) = (float)fVar4 * (fVar1 - -30.0) + *(float *)(in_EAX + 4);
    }
    else {
      *(float *)(in_EAX + 4) = (fVar1 - -130.0) + *(float *)(in_EAX + 4);
    }
    if (-80.0 <= fVar2) {
      if (80.0 < fVar2) {
        if (fVar2 <= 160.0) {
          fVar4 = (float10)FUN_005de620();
          *(float *)(in_EAX + 8) = (float)fVar4 * (fVar2 - 80.0) + *(float *)(in_EAX + 8);
        }
        else {
          *(float *)(in_EAX + 8) = (fVar2 - 80.0) + *(float *)(in_EAX + 8);
        }
      }
    }
    else if (-160.0 <= fVar2) {
      fVar4 = (float10)FUN_005de620();
      *(float *)(in_EAX + 8) = (float)fVar4 * (fVar2 - -80.0) + *(float *)(in_EAX + 8);
    }
    else {
      *(float *)(in_EAX + 8) = (fVar2 - -80.0) + *(float *)(in_EAX + 8);
    }
    *unaff_EDI = *(float *)(in_EAX + 4);
    unaff_EDI[1] = *(float *)(in_EAX + 8);
    *unaff_EDI = *unaff_EDI + *(float *)(in_EAX + 0xc);
    fVar1 = *(float *)(in_EAX + 0x10) + unaff_EDI[1];
  }
  else {
    *(float *)(in_EAX + 4) = *unaff_EBX;
    *(float *)(in_EAX + 8) = unaff_EBX[1];
    *unaff_EDI = *(float *)(in_EAX + 4);
    fVar1 = *(float *)(in_EAX + 8);
  }
  unaff_EDI[1] = fVar1;
  FUN_00438370();
  if (in_EAX[0x30] == '\0') {
    local_10._4_4_ = 0.0;
    in_EAX[0x3c] = '\0';
    in_EAX[0x3d] = '\0';
    in_EAX[0x3e] = '\0';
    in_EAX[0x3f] = '\0';
  }
  else {
    *(int *)(in_EAX + 0x34) = *(int *)(in_EAX + 0x34) + -1;
    if (*(int *)(in_EAX + 0x34) < 1) {
      in_EAX[0x30] = in_EAX[0x30] + -1;
    }
    local_10 = *(undefined8 *)(in_EAX + 0x44);
    if (0 < *(int *)(in_EAX + 0x38)) {
      fVar4 = (float10)FUN_005dedd0();
      local_10._4_4_ = (float)((ulonglong)local_10 >> 0x20);
      local_10 = CONCAT44((float)fVar4 * local_10._4_4_,(float)fVar4 * (float)local_10);
    }
    iVar3 = DAT_00628aec * 0x343fd + 0x269ec3;
    DAT_00628aec = iVar3 * 0x343fd + 0x269ec3;
    local_10._4_4_ = ((float)(iVar3 >> 0x10) / 32767.0) * local_10._4_4_;
    *(float *)(in_EAX + 0x3c) = ((float)(DAT_00628aec >> 0x10) / 32767.0) * (float)local_10;
  }
  *(float *)(in_EAX + 0x40) = local_10._4_4_;
  *unaff_EDI = *(float *)(in_EAX + 0x3c) + *unaff_EDI;
  unaff_EDI[1] = *(float *)(in_EAX + 0x40) + unaff_EDI[1];
  return;
}

