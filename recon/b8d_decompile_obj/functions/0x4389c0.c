// rea decompile_all
// name: FUN_004389c0
// address: 0x4389c0
// body: available
// range: 0x4389c0-0x438a3c inclusive
// range: 0x438a40-0x438b27 inclusive
// range: 0x438b30-0x438f63 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_004389c0(float *param_1,int param_2,float *param_3,int param_4,float *param_5,
                 undefined4 param_6,float *param_7,undefined4 *param_8)

{
  float fVar1;
  float fVar2;
  float *in_EAX;
  float *pfVar3;
  float *pfVar4;
  int iVar5;
  int iVar6;
  float local_338;
  float local_334;
  float local_330;
  float local_32c;
  float local_328;
  int local_324;
  undefined1 *local_318;
  undefined1 local_304 [256];
  float local_204 [129];
  
  if (1 < param_4) {
    local_324 = 0;
    local_330 = 0.0;
    if (0 < param_2) {
      local_318 = local_304;
      pfVar3 = local_204;
      iVar6 = (int)param_1 - (int)pfVar3;
      iVar5 = param_2 * 8 + -8;
      do {
        fVar1 = *(float *)(iVar5 + (int)param_1);
        pfVar4 = (float *)(iVar6 + (int)pfVar3);
        fVar2 = *pfVar4;
        *pfVar3 = -(pfVar4[1] - *(float *)(iVar5 + 4 + (int)param_1));
        *(float *)((int)pfVar4 + (int)local_204 + (4 - (int)param_1)) = fVar2 - fVar1;
        in_EAX = (float *)FUN_00439130(param_1,param_3,param_4,param_6,local_318,*param_8);
        if ((char)in_EAX == '\0') goto LAB_004389e1;
        local_324 = local_324 + 1;
        local_318 = local_318 + 4;
        iVar5 = (int)local_330 * 8;
        local_330 = (float)((int)local_330 + 1);
        pfVar3 = pfVar3 + 2;
      } while ((int)local_330 < param_2);
    }
    local_330 = 0.0;
    if (0 < param_4) {
      pfVar3 = local_204 + local_324 * 2;
      local_318 = local_304 + local_324 * 4;
      iVar5 = param_4 * 8 + -8;
      do {
        fVar1 = *(float *)(iVar5 + (int)param_3);
        fVar2 = param_3[(int)local_330 * 2];
        *pfVar3 = -(param_3[(int)local_330 * 2 + 1] - *(float *)(iVar5 + 4 + (int)param_3));
        pfVar3[1] = fVar2 - fVar1;
        in_EAX = (float *)FUN_00439130(param_1,param_3,param_4,param_6,local_318,*param_8);
        if ((char)in_EAX == '\0') goto LAB_004389e1;
        local_324 = local_324 + 1;
        local_318 = local_318 + 4;
        iVar6 = (int)local_330 + 1;
        pfVar3 = pfVar3 + 2;
        iVar5 = (int)local_330 * 8;
        local_330 = (float)iVar6;
      } while (iVar6 < param_4);
    }
    if (param_4 == 2) {
      fVar1 = param_3[3];
      fVar2 = param_3[1];
      local_204[local_324 * 2] = param_3[2] - *param_3;
      local_204[local_324 * 2 + 1] = fVar1 - fVar2;
      in_EAX = (float *)FUN_00439130(param_1,param_3,2,param_6,local_304 + local_324 * 4,*param_8);
      if ((char)in_EAX == '\0') goto LAB_004389e1;
      local_324 = local_324 + 1;
    }
    if (param_2 == 2) {
      fVar1 = param_1[3];
      fVar2 = param_1[1];
      local_204[local_324 * 2] = param_1[2] - *param_1;
      local_204[local_324 * 2 + 1] = fVar1 - fVar2;
      in_EAX = (float *)FUN_00439130(param_1,param_3,param_4,param_6,local_304 + local_324 * 4,
                                     *param_8);
      if ((char)in_EAX == '\0') goto LAB_004389e1;
      local_324 = local_324 + 1;
    }
    in_EAX = (float *)FUN_004392c0(local_304,local_324,param_8);
    if ((char)in_EAX != '\0') {
      local_338 = 0.0;
      local_334 = 0.0;
      iVar5 = 0;
      local_32c = 0.0;
      local_328 = 0.0;
      if (3 < param_2) {
        iVar6 = (param_2 - 4U >> 2) + 1;
        iVar5 = iVar6 * 4;
        pfVar3 = param_1 + 5;
        do {
          in_EAX = pfVar3 + 8;
          iVar6 = iVar6 + -1;
          local_338 = pfVar3[1] + pfVar3[-1] + pfVar3[-3] + pfVar3[-5] + local_338;
          local_334 = pfVar3[2] + *pfVar3 + pfVar3[-2] + pfVar3[-4] + local_334;
          pfVar3 = in_EAX;
        } while (iVar6 != 0);
      }
      while (iVar5 < param_2) {
        iVar6 = iVar5 * 2;
        iVar5 = iVar5 + 1;
        local_338 = param_1[iVar6] + local_338;
        local_334 = param_1[iVar5 * 2 + -1] + local_334;
      }
      pfVar3 = (float *)((uint)in_EAX & 0xffff0000);
      if ((float)param_2 == 0.0) {
        local_330 = 0.0001;
      }
      else {
        local_330 = 1.0 / (float)param_2;
      }
      iVar5 = 0;
      fVar1 = 0.0001;
      if (3 < param_4) {
        iVar6 = (param_4 - 4U >> 2) + 1;
        iVar5 = iVar6 * 4;
        pfVar4 = param_3 + 5;
        do {
          pfVar3 = pfVar4 + 8;
          iVar6 = iVar6 + -1;
          local_32c = pfVar4[1] + pfVar4[-1] + pfVar4[-3] + pfVar4[-5] + local_32c;
          local_328 = pfVar4[2] + pfVar4[-2] + pfVar4[-4] + local_328 + *pfVar4;
          pfVar4 = pfVar3;
        } while (iVar6 != 0);
      }
      while (iVar5 < param_4) {
        iVar6 = iVar5 * 2;
        iVar5 = iVar5 + 1;
        local_32c = param_3[iVar6] + local_32c;
        local_328 = param_3[iVar5 * 2 + -1] + local_328;
      }
      if ((float)param_4 != 0.0) {
        fVar1 = 1.0 / (float)param_4;
      }
      fVar1 = ((param_5[1] + local_330 * local_334) - fVar1 * local_328) * param_7[1] +
              *param_7 * ((*param_5 + local_338 * local_330) - local_32c * fVar1);
      if (0.0 < fVar1 == 0 && (fVar1 == 0.0) == 0) {
        *param_7 = -*param_7;
        param_7[1] = -param_7[1];
      }
      return CONCAT31((int3)(CONCAT22((short)((uint)pfVar3 >> 0x10),
                                      (ushort)(0.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                                      (ushort)(fVar1 == 0.0) << 0xe) >> 8),1);
    }
  }
LAB_004389e1:
  return (uint)in_EAX & 0xffffff00;
}

