// rea decompile_all
// name: FUN_004364e0
// address: 0x4364e0
// body: available
// range: 0x4364e0-0x436778 inclusive
// range: 0x436780-0x436879 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004364e0(int *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  int *in_EAX;
  int iVar8;
  int *in_ECX;
  int iVar9;
  int *in_EDX;
  float *pfVar10;
  float *pfVar11;
  int iVar12;
  float10 fVar13;
  float fStack_50;
  int iStack_40;
  
  param_1[9] = *in_EAX;
  param_1[10] = in_EAX[1];
  param_1[0xb] = *in_EDX;
  param_1[0xc] = in_EDX[1];
  param_1[0xd] = *in_ECX;
  param_1[0xe] = in_ECX[1];
  iVar8 = param_1[8];
  fVar1 = (float)param_1[0xd];
  param_1[7] = param_1[7] + 10;
  pfVar11 = (float *)param_1[6];
  iVar12 = *param_1;
  fVar2 = (float)param_1[0xe];
  iVar9 = param_1[1];
  fVar13 = (float10)FUN_005deb4a();
  fVar3 = (float)fVar13;
  param_1[9] = (int)fVar3;
  if (fVar3 < 0.0) {
    param_1[9] = (int)(fVar3 + (float)*(int *)(iVar8 + 0x24));
  }
  fVar13 = (float10)FUN_005deb4a();
  fVar3 = (float)fVar13;
  param_1[10] = (int)fVar3;
  if (fVar3 < 0.0) {
    param_1[10] = (int)((float)*(int *)(iVar8 + 0x28) + fVar3);
  }
  if (0.0 <= (float)param_1[0xd]) {
    fVar3 = (float)param_1[0xb];
  }
  else {
    fVar3 = (float)param_1[0xb] - fVar1;
  }
  if (0.0 <= (float)param_1[0xe]) {
    fVar4 = (float)param_1[0xc];
  }
  else {
    fVar4 = (float)param_1[0xc] - fVar2;
  }
  iVar8 = 0;
  if (0 < param_1[5]) {
    do {
      fVar6 = (float)iVar8 * (fVar2 / (float)iVar9);
      if ((float)param_1[0xe] <= 0.0) {
        fStack_50 = 0.0;
      }
      else {
        fStack_50 = fVar6 / (float)param_1[0xe];
        if (1.0 < fStack_50) {
          fStack_50 = 0.0;
        }
        fStack_50 = (float)param_1[10] / (float)*(int *)(param_1[8] + 0x28) + fStack_50;
        if (1.0 < fStack_50) {
          fVar13 = (float10)FUN_005deb4a();
          fStack_50 = (float)fVar13;
        }
      }
      iStack_40 = 0;
      if (0 < param_1[4]) {
        pfVar10 = pfVar11;
        do {
          fVar7 = (float)iStack_40 * (fVar1 / (float)iVar12);
          *pfVar10 = fVar7;
          pfVar10[1] = fVar6 + fVar4;
          fVar5 = (float)param_1[0xd];
          pfVar10[2] = fVar7 / fVar5;
          if (1.0 < fVar7 / fVar5) {
            pfVar10[2] = 1.0;
          }
          fVar5 = (float)param_1[9] / (float)*(int *)(param_1[8] + 0x24) + pfVar10[2];
          pfVar10[2] = fVar5;
          if (1.0 < fVar5) {
            fVar13 = (float10)FUN_005deb4a();
            pfVar10[2] = (float)fVar13;
          }
          pfVar10[4] = -NAN;
          pfVar10[3] = fStack_50;
          iStack_40 = iStack_40 + 1;
          pfVar11 = pfVar10 + 6;
          *pfVar10 = fVar7 + fVar3;
          pfVar10 = pfVar11;
        } while (iStack_40 < param_1[4]);
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < param_1[5]);
  }
  pfVar11 = (float *)param_1[6];
  if (param_2 == 0) {
    iStack_40 = 0;
    if (0 < param_1[5]) {
      do {
        iVar12 = 0;
        if (0 < param_1[4]) {
          do {
            if (((0 < iVar12) && (0 < iStack_40)) && (iVar12 < param_1[4] + -1)) {
              fVar13 = (float10)FUN_005dedd0();
              *pfVar11 = (float)fVar13 * 16.0 + *pfVar11;
            }
            iVar12 = iVar12 + 1;
            pfVar11 = pfVar11 + 6;
          } while (iVar12 < param_1[4]);
        }
        iStack_40 = iStack_40 + 1;
      } while (iStack_40 < param_1[5]);
    }
  }
  else {
    iVar12 = 0;
    if (0 < param_1[5]) {
      do {
        iVar9 = 0;
        if (0 < param_1[4]) {
          do {
            DAT_00628aec = DAT_00628aec * 0x343fd + 0x269ec3;
            pfVar11[5] = (float)((int)((DAT_00628aec >> 0x10 & 0x7fffU) * 1000) >> 0xf);
            iVar9 = iVar9 + 1;
            pfVar11 = pfVar11 + 6;
          } while (iVar9 < param_1[4]);
        }
        iVar12 = iVar12 + 1;
      } while (iVar12 < param_1[5]);
      FUN_00436c10();
      return;
    }
  }
  FUN_00436c10();
  return;
}

