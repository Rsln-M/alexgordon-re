// rea decompile_all
// name: FUN_00439130
// address: 0x439130
// body: available
// range: 0x439130-0x4392b6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined4
FUN_00439130(undefined4 param_1,undefined4 param_2,undefined4 param_3,float *param_4,float *param_5,
            float param_6)

{
  float fVar1;
  float fVar2;
  undefined2 extraout_var;
  undefined3 uVar4;
  undefined4 uVar3;
  float *unaff_ESI;
  float *unaff_EDI;
  ushort uVar5;
  float local_14;
  float local_10;
  float local_8;
  float local_4;
  
  FUN_00438f70();
  FUN_00438f70(param_3,&local_8);
  fVar1 = *unaff_ESI * *unaff_EDI + unaff_EDI[1] * unaff_ESI[1];
  local_8 = (fVar1 + local_14) - local_8;
  local_4 = local_4 - (fVar1 + local_10);
  if ((local_8 <= 0.0) && (local_4 <= 0.0)) {
    uVar4 = (undefined3)
            (CONCAT22(extraout_var,
                      (ushort)(local_8 < local_4) << 8 |
                      (ushort)(NAN(local_8) || NAN(local_4)) << 10 |
                      (ushort)(local_8 == local_4) << 0xe) >> 8);
    if (local_8 < local_4 == 0 && (local_8 == local_4) == 0) {
      *param_5 = local_8;
      return CONCAT31(uVar4,1);
    }
    *param_5 = local_4;
    return CONCAT31(uVar4,1);
  }
  fVar2 = *unaff_ESI * *param_4 + param_4[1] * unaff_ESI[1];
  fVar1 = ABS(fVar2);
  uVar5 = (ushort)(fVar1 < 1e-07) << 8 | (ushort)NAN(fVar1) << 10 | (ushort)(fVar1 == 1e-07) << 0xe;
  if (fVar1 >= 1e-07) {
    fVar1 = -local_8 / fVar2;
    local_4 = local_4 / fVar2;
    fVar2 = local_4;
    if (local_4 < fVar1) {
      fVar2 = fVar1;
      fVar1 = local_4;
    }
    if (0.0 < fVar1) {
      fVar2 = fVar1;
    }
    *param_5 = fVar2;
    uVar5 = (ushort)(fVar2 < 0.0) << 8 | (ushort)NAN(fVar2) << 10 | (ushort)(fVar2 == 0.0) << 0xe;
    if (fVar2 >= 0.0) {
      uVar3 = CONCAT22(extraout_var,
                       (ushort)(param_6 < fVar2) << 8 | (ushort)(NAN(param_6) || NAN(fVar2)) << 10 |
                       (ushort)(param_6 == fVar2) << 0xe);
      if (param_6 >= fVar2) {
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
      return uVar3;
    }
  }
  return CONCAT22(extraout_var,uVar5);
}

