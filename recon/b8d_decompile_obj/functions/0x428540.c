// rea decompile_all
// name: FUN_00428540
// address: 0x428540
// body: available
// range: 0x428540-0x428ab6 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00428540(float *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int iVar5;
  float fVar6;
  float fVar7;
  undefined8 uVar8;
  char cVar9;
  int unaff_ESI;
  float local_74;
  undefined8 local_70;
  float local_68;
  float local_64;
  uint local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_38;
  float local_34;
  double local_30;
  int local_28;
  int local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  local_50 = *param_1;
  if (param_1[2] <= local_50) {
    local_38 = param_1[2];
    local_48 = *param_1;
  }
  else {
    local_38 = *param_1;
    local_48 = param_1[2];
  }
  local_4c = param_1[1];
  if (param_1[3] <= local_4c) {
    local_34 = param_1[3];
    local_44 = param_1[1];
  }
  else {
    local_34 = param_1[1];
    local_44 = param_1[3];
  }
  fVar1 = *(float *)(unaff_ESI + 0x20);
  local_30 = (double)local_38;
  if ((NAN(local_38) || NAN(fVar1)) || local_38 < fVar1 == (local_38 == fVar1)) {
    if (*(float *)(unaff_ESI + 0x28) < local_38) {
      return;
    }
  }
  else if (local_48 < fVar1) {
    return;
  }
  fVar1 = *(float *)(unaff_ESI + 0x24);
  if ((NAN(local_34) || NAN(fVar1)) || local_34 < fVar1 == (local_34 == fVar1)) {
    if (*(float *)(unaff_ESI + 0x2c) < local_34) {
      return;
    }
  }
  else if (local_44 < fVar1) {
    return;
  }
  local_70 = 0;
  local_68 = param_1[2] - local_50;
  local_64 = param_1[3] - local_4c;
  local_50 = *(float *)(unaff_ESI + 0x10) - local_50;
  local_4c = *(float *)(unaff_ESI + 0x14) - local_4c;
  local_54 = 1.0;
  cVar9 = FUN_00438520(&local_70,unaff_ESI + 0x18,&local_5c,&local_54);
  if ((cVar9 != '\0') && (local_58 < -0.4)) {
    local_5c = *(float *)(unaff_ESI + 0x38);
    iVar4 = *(int *)(*(int *)(unaff_ESI + 0x34) + 0x28);
    local_74 = *(float *)(unaff_ESI + 0x20);
    iVar5 = *(int *)(unaff_ESI + 0x30);
    local_54 = *(float *)(iVar5 + 0x24);
    fVar1 = *(float *)(unaff_ESI + 0x28);
    local_60 = 0;
    if (local_74 < (float)local_30) {
      local_60 = (uint)ROUND((float)local_30 - local_74);
      local_74 = local_38;
    }
    if (local_48 < fVar1) {
      local_54 = (float)((int)local_54 - (int)ROUND(fVar1 - local_48));
      fVar1 = local_48;
    }
    fVar3 = local_54;
    if ((int)local_60 < (int)local_54) {
      fVar2 = param_1[1];
      if (fVar2 != param_1[3]) {
        fVar3 = *param_1;
        fVar6 = param_1[3] - fVar2;
        fVar7 = ((local_74 - fVar3) * fVar6) / (param_1[2] - fVar3) + fVar2;
        local_50 = ((fVar1 - fVar3) * fVar6) / (param_1[2] - fVar3) + fVar2;
        fVar3 = *(float *)(iVar4 + 0x1c0) * _DAT_0062f548;
        local_38 = (local_74 - fVar3) + _DAT_00628aac + _DAT_0062f550;
        fVar2 = *(float *)(iVar4 + 0x1c4) * _DAT_0062f54c;
        local_34 = (fVar7 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
        local_18 = (fVar1 - fVar3) + _DAT_00628aac + _DAT_0062f550;
        local_44 = (local_50 - fVar2) + _DAT_00628ab0 + _DAT_0062f554;
        local_74 = fVar7 - *(float *)(unaff_ESI + 0x14);
        local_70._0_4_ = local_50 - *(float *)(unaff_ESI + 0x14);
        local_70._4_4_ = (undefined4)((ulonglong)(double)_DAT_00628ab0 >> 0x20);
        if (0.0 <= local_74) {
          if ((!NAN(local_5c) && !NAN(local_74)) && local_5c < local_74 != (local_5c == local_74)) {
            local_74 = local_5c;
          }
        }
        else {
          local_74 = 0.0;
        }
        if (0.0 <= (float)local_70) {
          if (local_5c <= (float)local_70) {
            local_70._0_4_ = local_5c;
          }
        }
        else {
          local_70._0_4_ = 0.0;
        }
        local_14 = (float)*(int *)(iVar5 + 0x28) * 0.6;
        local_1c = local_34 - local_14;
        local_14 = local_44 - local_14;
        local_4 = (float)*(int *)(iVar5 + 0x28) * 0.4;
        local_c = local_4 + local_44;
        local_4 = local_34 + local_4;
        local_30 = (double)local_5c;
        local_74._0_1_ = (undefined1)(int)ROUND(((local_5c - local_74) * 255.0) / local_5c);
        *(undefined1 *)(unaff_ESI + 0x4f) = local_74._0_1_;
        *(undefined1 *)(unaff_ESI + 0x5b) = local_74._0_1_;
        local_48 = ((local_5c - (float)local_70) * 255.0) / local_5c;
        local_70 = CONCAT44(local_70._4_4_,(int)ROUND(local_48));
        uVar8 = local_70;
        local_70._0_1_ = (undefined1)(int)ROUND(local_48);
        *(undefined1 *)(unaff_ESI + 0x53) = (undefined1)local_70;
        *(undefined1 *)(unaff_ESI + 0x57) = (undefined1)local_70;
        local_70 = uVar8;
        local_20 = local_38;
        local_10 = local_18;
        local_8 = local_38;
        FUN_00402210(iVar5,0,0,(float)(int)local_60,0,(float)(int)local_54,
                     (float)*(int *)(iVar5 + 0x28));
        return;
      }
      fVar1 = param_1[1] - *(float *)(unaff_ESI + 0x14);
      if ((0.0 <= fVar1) &&
         ((NAN(local_5c) || NAN(fVar1)) || local_5c < fVar1 == (local_5c == fVar1))) {
        local_38 = (local_74 - *(float *)(iVar4 + 0x1c0) * _DAT_0062f548) + _DAT_00628aac +
                   _DAT_0062f550;
        local_34 = _DAT_0062f554 +
                   _DAT_00628ab0 + (param_1[1] - *(float *)(iVar4 + 0x1c4) * _DAT_0062f54c);
        local_54 = ((local_5c - fVar1) * 255.0) / local_5c;
        local_70 = CONCAT44(local_70._4_4_,(int)ROUND(local_54));
        FUN_004af570(0xff,(int)ROUND(local_54));
        FUN_004d2810();
        local_28 = (int)fVar3 - local_60;
        local_24 = *(int *)(iVar5 + 0x28);
        local_54 = local_34 - (float)local_24 * 0.5;
        local_30 = (double)(ulonglong)local_60;
        FUN_004d31b0(iVar5,local_38,local_54,&local_30);
        return;
      }
    }
  }
  return;
}

