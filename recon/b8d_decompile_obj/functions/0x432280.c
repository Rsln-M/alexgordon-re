// rea decompile_all
// name: FUN_00432280
// address: 0x432280
// body: available
// range: 0x432280-0x43264c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432280(void)

{
  float *pfVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  int unaff_ESI;
  float10 fVar8;
  float10 extraout_ST0;
  float10 fVar9;
  float10 extraout_ST1;
  float fVar10;
  float local_30;
  float local_2c;
  int local_20;
  float local_1c;
  
  if (*(int *)(unaff_ESI + 0x24) < 0) {
    *(undefined4 *)(unaff_ESI + 0x24) = 0;
    *(undefined4 *)(unaff_ESI + 0xbc) = 0;
  }
  *(int *)(unaff_ESI + 0x24) = *(int *)(unaff_ESI + 0x24) + 10;
  iVar3 = *(int *)(unaff_ESI + 0x24) - *(int *)(unaff_ESI + 0x3c);
  if (-1 < iVar3) {
    pfVar1 = (float *)(unaff_ESI + 0xc);
    *(float *)(unaff_ESI + 4) = *(float *)(unaff_ESI + 0xc) + *(float *)(unaff_ESI + 4);
    *(float *)(unaff_ESI + 8) = *(float *)(unaff_ESI + 0x10) + *(float *)(unaff_ESI + 8);
    FUN_00432bd0();
    *pfVar1 = *(float *)(unaff_ESI + 0xcc) * *pfVar1;
    *(float *)(unaff_ESI + 0x10) = *(float *)(unaff_ESI + 0xcc) * *(float *)(unaff_ESI + 0x10);
    *pfVar1 = *(float *)(unaff_ESI + 0xc4) + *pfVar1;
    *(float *)(unaff_ESI + 0x10) = *(float *)(unaff_ESI + 200) + *(float *)(unaff_ESI + 0x10);
    if (*(int *)(unaff_ESI + 0x28) == 0) {
      local_1c = *(float *)(unaff_ESI + 0x40);
      iVar4 = (int)ROUND(local_1c);
    }
    else {
      local_1c = (*(float *)(unaff_ESI + 0x40) * (float)iVar3) / 1000.0;
      iVar4 = (int)ROUND(local_1c) - *(int *)(unaff_ESI + 0xbc);
    }
    local_20 = 0;
    if (0 < iVar4) {
      while( true ) {
        fVar9 = (float10)10000.0;
        iVar6 = *(int *)(unaff_ESI + 0xc0);
        iVar5 = 0;
        if (*(int *)(iVar6 + 4) < 1) break;
        pbVar7 = *(byte **)(iVar6 + 8);
        while ((*pbVar7 & 1) != 0) {
          iVar5 = iVar5 + 1;
          pbVar7 = pbVar7 + 0x38;
          if (*(int *)(iVar6 + 4) <= iVar5) goto LAB_0043237e;
        }
        pbVar7 = *(byte **)(iVar6 + 8) + iVar5 * 0x38;
        if (pbVar7 == (byte *)0x0) break;
        pbVar7[0x30] = 0;
        pbVar7[0x31] = 0;
        pbVar7[0x32] = 0;
        pbVar7[0x33] = 0;
        *(undefined4 *)(pbVar7 + 0x34) = *(undefined4 *)(iVar6 + 0x20);
        if (*(int *)(iVar6 + 0x20) == 0) {
          *(byte **)(iVar6 + 0x1c) = pbVar7;
        }
        else {
          *(byte **)(*(int *)(iVar6 + 0x20) + 0x30) = pbVar7;
        }
        *(byte **)(iVar6 + 0x20) = pbVar7;
        iVar6 = thunk_FUN_004f00a0();
        fVar8 = (float10)(iVar6 % 10000) / fVar9;
        fVar10 = *(float *)(unaff_ESI + 0xd8);
        fVar2 = *(float *)(unaff_ESI + 0x18);
        iVar6 = thunk_FUN_004f00a0();
        local_2c = *(float *)(unaff_ESI + 0xdc) * (float)((float10)(iVar6 % 10000) / fVar9) +
                   *(float *)(unaff_ESI + 0x1c);
        iVar6 = thunk_FUN_004f00a0();
        local_30 = *(float *)(unaff_ESI + 0xe0) * (float)((float10)(iVar6 % 10000) / fVar9) +
                   *(float *)(unaff_ESI + 0x20);
        if ((float10)local_30 <= extraout_ST1) {
          if ((float10)local_30 < extraout_ST0) {
            local_30 = (float)extraout_ST0;
          }
        }
        else {
          local_30 = (float)extraout_ST1;
        }
        if ((float10)local_2c <= extraout_ST1) {
          if ((float10)local_2c < extraout_ST0) {
            local_2c = (float)extraout_ST0;
          }
        }
        else {
          local_2c = (float)extraout_ST1;
        }
        fVar9 = (float10)(fVar10 * (float)fVar8 + fVar2);
        if (fVar9 <= extraout_ST1) {
          if (fVar9 < extraout_ST0) {
            fVar9 = extraout_ST0;
          }
        }
        else {
          fVar9 = extraout_ST1;
        }
        fVar10 = (float)fVar9;
        iVar6 = thunk_FUN_004f00a0(fVar10,local_2c,local_30);
        FUN_00432650(unaff_ESI,pbVar7,
                     *(undefined4 *)(unaff_ESI + 0xa8 + (iVar6 % *(int *)(unaff_ESI + 0xa4)) * 4),
                     fVar10,local_2c,local_30);
        if (*(int *)(unaff_ESI + 0xe4) != 0) {
          iVar6 = thunk_FUN_004f00a0();
          local_1c = (float)(iVar6 % *(int *)(unaff_ESI + 0xe8));
          iVar6 = *(int *)(unaff_ESI + 0xe4);
          *(float *)(pbVar7 + 4) = *(float *)(pbVar7 + 4) + *(float *)(iVar6 + (int)local_1c * 8);
          *(float *)(pbVar7 + 8) =
               *(float *)(iVar6 + 4 + (int)local_1c * 8) + *(float *)(pbVar7 + 8);
        }
        if (*(int *)(unaff_ESI + 0xec) != 0) {
          if ((*(int *)(unaff_ESI + 0xe4) == 0) ||
             (*(int *)(unaff_ESI + 0xf0) != *(int *)(unaff_ESI + 0xe8))) {
            iVar6 = thunk_FUN_004f00a0();
            local_1c = (float)(iVar6 % *(int *)(unaff_ESI + 0xf0));
          }
          iVar6 = thunk_FUN_004f00a0();
          pfVar1 = (float *)(*(int *)(unaff_ESI + 0xec) + (int)local_1c * 8);
          fVar2 = *(float *)(unaff_ESI + 0xf8) * ((float)(iVar6 % 10000) / 10000.0) +
                  *(float *)(unaff_ESI + 0xf4);
          fVar10 = pfVar1[1];
          *(float *)(pbVar7 + 0xc) = *(float *)(pbVar7 + 0xc) + fVar2 * *pfVar1;
          *(float *)(pbVar7 + 0x10) = *(float *)(pbVar7 + 0x10) + fVar2 * fVar10;
        }
        local_20 = local_20 + 1;
        *(float *)(pbVar7 + 4) = *(float *)(pbVar7 + 4) + *(float *)(unaff_ESI + 0xd0);
        *(float *)(pbVar7 + 8) = *(float *)(unaff_ESI + 0xd4) + *(float *)(pbVar7 + 8);
        *(float *)(pbVar7 + 0xc) =
             *(float *)(unaff_ESI + 0xc) * *(float *)(unaff_ESI + 0x104) + *(float *)(pbVar7 + 0xc);
        *(float *)(pbVar7 + 0x10) =
             *(float *)(unaff_ESI + 0x10) * *(float *)(unaff_ESI + 0x104) +
             *(float *)(pbVar7 + 0x10);
        if (iVar4 <= local_20) break;
      }
    }
LAB_0043237e:
    *(int *)(unaff_ESI + 0xbc) = *(int *)(unaff_ESI + 0xbc) + local_20;
    if ((-1 < *(int *)(unaff_ESI + 0x28)) && (*(int *)(unaff_ESI + 0x28) <= iVar3)) {
      *(undefined1 *)(unaff_ESI + 0x38) = 0;
    }
  }
  return;
}

