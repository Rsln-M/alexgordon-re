// rea decompile_all
// name: FUN_00432890
// address: 0x432890
// body: available
// range: 0x432890-0x432ba5 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


int FUN_00432890(void)

{
  float fVar1;
  float fVar2;
  int iVar3;
  undefined2 extraout_var;
  int iVar4;
  int *unaff_ESI;
  float *unaff_EDI;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 fVar5;
  float10 extraout_ST1;
  float fVar6;
  float fVar7;
  
  iVar3 = *unaff_ESI;
  switch(*unaff_ESI) {
  case 0:
    *unaff_EDI = (float)unaff_ESI[1];
    unaff_EDI[1] = (float)unaff_ESI[2];
    return iVar3;
  case 1:
    iVar3 = thunk_FUN_004f00a0();
    break;
  case 2:
    iVar3 = thunk_FUN_004f00a0();
    *unaff_EDI = ((float)unaff_ESI[3] - (float)unaff_ESI[1]) * ((float)(iVar3 % 10000) / 10000.0) +
                 (float)unaff_ESI[1];
    iVar3 = thunk_FUN_004f00a0();
    unaff_EDI[1] = ((float)unaff_ESI[4] - (float)unaff_ESI[2]) *
                   (float)((float10)(iVar3 % 10000) / extraout_ST0) + (float)unaff_ESI[2];
    return iVar3 / 10000;
  case 3:
    iVar3 = thunk_FUN_004f00a0();
    fVar6 = (float)(iVar3 % 10000) / 10000.0;
    iVar3 = thunk_FUN_004f00a0();
    fVar7 = (float)((float10)(iVar3 % 10000) / extraout_ST0_00);
    fVar1 = fVar6 + fVar7;
    iVar3 = CONCAT22((short)((uint)(iVar3 / 10000) >> 0x10),
                     (ushort)(1.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                     (ushort)(fVar1 == 1.0) << 0xe);
    if (1.0 < fVar1 || (fVar1 == 1.0) != 0) {
      *unaff_EDI = (float)unaff_ESI[7] * (1.0 - fVar7) +
                   (float)unaff_ESI[5] * (1.0 - fVar6) + (float)unaff_ESI[1];
      unaff_EDI[1] = (1.0 - fVar6) * (float)unaff_ESI[6] + (float)unaff_ESI[2] +
                     (float)unaff_ESI[8] * (1.0 - fVar7);
      return iVar3;
    }
    fVar2 = (float)unaff_ESI[5] * fVar6 + (float)unaff_ESI[1];
    fVar1 = (float)unaff_ESI[7] * fVar7;
    goto LAB_004329c9;
  case 4:
    iVar3 = thunk_FUN_004f00a0();
    fVar6 = (float)(iVar3 % 10000) / 10000.0;
    iVar4 = thunk_FUN_004f00a0();
    iVar3 = iVar4 / 10000;
    fVar7 = (float)((float10)(iVar4 % 10000) / extraout_ST0_01);
    fVar1 = (float)unaff_ESI[1] + fVar6 * (float)unaff_ESI[5];
    fVar2 = fVar7 * (float)unaff_ESI[7];
LAB_004329c9:
    *unaff_EDI = fVar1 + fVar2;
    unaff_EDI[1] = fVar6 * (float)unaff_ESI[6] + (float)unaff_ESI[2] + (float)unaff_ESI[8] * fVar7;
    return iVar3;
  case 5:
    iVar3 = thunk_FUN_004f00a0();
    *unaff_EDI = (float)(iVar3 % 10000) / 10000.0 - 0.5;
    iVar3 = thunk_FUN_004f00a0();
    fVar7 = (float)((float10)(float)((float10)(iVar3 % 10000) / extraout_ST1) - extraout_ST0_02);
    unaff_EDI[1] = fVar7;
    fVar5 = (float10)FUN_005deba0(fVar7,*unaff_EDI * *unaff_EDI + fVar7 * fVar7);
    if (0.001 < (float)fVar5) {
      fVar6 = 1.0 / (float)fVar5;
      *unaff_EDI = fVar6 * *unaff_EDI;
      unaff_EDI[1] = fVar6 * fVar7;
    }
    fVar7 = (float)unaff_ESI[9];
    fVar6 = (float)unaff_ESI[10];
    iVar3 = CONCAT22(extraout_var,
                     (ushort)(fVar6 < fVar7) << 8 | (ushort)(NAN(fVar6) || NAN(fVar7)) << 10 |
                     (ushort)(fVar6 == fVar7) << 0xe);
    if (fVar6 == fVar7) {
      fVar7 = (float)unaff_ESI[9];
    }
    else {
      iVar4 = thunk_FUN_004f00a0();
      iVar3 = iVar4 / 10000;
      fVar7 = ((float)unaff_ESI[9] - (float)unaff_ESI[10]) * ((float)(iVar4 % 10000) / 10000.0) +
              (float)unaff_ESI[10];
    }
    *unaff_EDI = fVar7 * *unaff_EDI;
    unaff_EDI[1] = fVar7 * unaff_EDI[1];
    *unaff_EDI = (float)unaff_ESI[5] * *unaff_EDI;
    unaff_EDI[1] = (float)unaff_ESI[6] * unaff_EDI[1];
    *unaff_EDI = (float)unaff_ESI[1] + *unaff_EDI;
    unaff_EDI[1] = (float)unaff_ESI[2] + unaff_EDI[1];
    return iVar3;
  default:
    *unaff_EDI = 0.0;
    unaff_EDI[1] = 0.0;
    return iVar3;
  case 7:
    iVar3 = thunk_FUN_004f00a0();
  }
  fVar7 = (float)(iVar3 % 10000) / 10000.0;
  *unaff_EDI = (float)unaff_ESI[1] + fVar7 * (float)unaff_ESI[3];
  unaff_EDI[1] = fVar7 * (float)unaff_ESI[4] + (float)unaff_ESI[2];
  return iVar3 / 10000;
}

