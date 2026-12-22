// rea decompile_all
// name: FUN_00436c10
// address: 0x436c10
// body: available
// range: 0x436c10-0x43756e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00436c10(void)

{
  float *pfVar1;
  float fVar2;
  int iVar3;
  float fVar4;
  int *unaff_EBX;
  int iVar5;
  float *pfVar6;
  float10 fVar7;
  float *pfVar8;
  float *pfVar9;
  undefined8 uVar10;
  float *pfVar11;
  int local_20c;
  int local_208;
  float local_204;
  float local_200;
  float local_1fc;
  float local_1f8;
  float local_1f4;
  float local_1f0;
  float local_1ec;
  float local_1e8;
  float local_1e4;
  float local_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1bc;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float local_198;
  float local_194;
  float local_190;
  float local_18c [5];
  float local_178;
  undefined4 local_174;
  undefined4 local_170;
  float local_16c;
  float local_168;
  float local_164;
  float local_160;
  float local_15c;
  undefined4 local_158;
  undefined4 local_154;
  float local_150;
  float local_14c;
  float local_148;
  undefined4 local_144;
  undefined4 local_140;
  float local_13c;
  float local_138;
  undefined4 local_134;
  float local_130;
  undefined4 local_12c;
  float local_128;
  float local_124;
  float local_120;
  float local_11c;
  float local_118;
  float local_114 [3];
  float local_108;
  float local_104;
  float local_100;
  undefined4 local_fc;
  float local_f8;
  float local_f4;
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  undefined4 local_b0;
  float local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  undefined4 local_9c;
  float local_98;
  float local_94 [3];
  float local_88;
  float local_84 [3];
  float local_78;
  float local_74;
  undefined4 local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  undefined4 local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  float local_8;
  
  fVar7 = (float10)FUN_005c3a00((double)((((float)*(int *)(unaff_EBX[8] + 0x24) -
                                          (float)unaff_EBX[9]) * (float)*unaff_EBX) /
                                        (float)*(int *)(unaff_EBX[8] + 0x24)),&local_1d4);
  local_1f4 = (float)fVar7;
  fVar7 = (float10)FUN_005c3a00((double)((((float)*(int *)(unaff_EBX[8] + 0x28) -
                                          (float)unaff_EBX[10]) * (float)unaff_EBX[1]) /
                                        (float)*(int *)(unaff_EBX[8] + 0x28)),&local_1d4);
  fVar2 = (float)fVar7;
  pfVar6 = (float *)unaff_EBX[6];
  local_208 = 0;
  local_20c = 0;
  if (unaff_EBX[1] < 1) {
    unaff_EBX[2] = 0;
    return;
  }
  fVar4 = local_1f4;
  local_1f0 = fVar2;
  do {
    iVar5 = 0;
    if (0 < *unaff_EBX) {
      do {
        pfVar1 = pfVar6 + unaff_EBX[4] * 6;
        if (pfVar6[3] <= pfVar6[unaff_EBX[4] * 6 + 3]) {
          if (pfVar6[2] <= pfVar6[8]) {
            pfVar11 = local_84 + 2;
            local_84[2] = pfVar1[2];
            local_78 = pfVar1[3];
            pfVar9 = &local_4c;
            pfVar8 = &local_3c;
            local_2c = pfVar1[8];
            local_28 = pfVar1[9];
            local_6c = pfVar6[8];
            local_68 = pfVar6[9];
            local_1c = pfVar6[2];
            local_18 = pfVar6[3];
            local_5c = *pfVar1;
            local_58 = pfVar1[1];
            local_1d4 = pfVar1[6];
            local_1d0 = pfVar1[7];
            uVar10 = CONCAT44(&local_6c,&local_5c);
            local_4c = pfVar6[6];
            local_48 = pfVar6[7];
            local_3c = *pfVar6;
            local_38 = pfVar6[1];
          }
          else {
            local_1b4 = (pfVar6[6] - *pfVar6) * fVar4 + *pfVar6;
            local_1b0 = (pfVar6[7] - pfVar6[1]) * fVar4 + pfVar6[1];
            local_1c4 = (pfVar1[6] - *pfVar1) * fVar4 + *pfVar1;
            local_1c0 = (pfVar1[7] - pfVar1[1]) * fVar4 + pfVar1[1];
            local_204 = (pfVar6[9] - pfVar6[3]) * fVar4 + pfVar6[3];
            local_200 = pfVar1[3] + (pfVar1[9] - pfVar1[3]) * fVar4;
            local_13c = pfVar1[2];
            local_138 = pfVar1[3];
            local_fc = 0x3f800000;
            local_12c = 0x3f800000;
            local_ec = pfVar6[2];
            local_e8 = pfVar6[3];
            local_11c = *pfVar1;
            local_118 = pfVar1[1];
            local_114[2] = *pfVar6;
            local_108 = pfVar6[1];
            local_128 = local_204;
            local_f8 = local_200;
            FUN_00437570(&local_208,local_114 + 2,&local_1b4,&local_11c,&local_12c,&local_13c);
            iVar3 = unaff_EBX[4];
            local_dc = 0.0;
            local_d8 = local_200;
            local_ac = pfVar6[iVar3 * 6 + 8];
            local_a8 = pfVar6[iVar3 * 6 + 9];
            pfVar11 = &local_dc;
            local_cc = pfVar6[8];
            local_c8 = pfVar6[9];
            pfVar9 = &local_bc;
            local_9c = 0;
            local_98 = local_204;
            local_94[2] = pfVar6[iVar3 * 6 + 6];
            local_88 = pfVar6[iVar3 * 6 + 7];
            local_bc = pfVar6[6];
            uVar10 = CONCAT44(&local_cc,&local_1c4);
            local_b8 = pfVar6[7];
            pfVar8 = &local_1b4;
          }
        }
        else if (pfVar6[2] <= pfVar6[8]) {
          local_1ac = (*pfVar1 - *pfVar6) * fVar2 + *pfVar6;
          local_1a8 = (pfVar1[1] - pfVar6[1]) * fVar2 + pfVar6[1];
          local_1bc = (pfVar1[6] - pfVar6[6]) * fVar2 + pfVar6[6];
          local_1b8 = (pfVar1[7] - pfVar6[7]) * fVar2 + pfVar6[7];
          local_204 = pfVar6[2] - (pfVar1[2] - pfVar6[2]) * fVar2;
          local_200 = pfVar6[8] - (pfVar1[8] - pfVar6[8]) * fVar2;
          local_84[1] = 1.0;
          local_70 = 0x3f800000;
          local_f4 = pfVar6[8];
          local_f0 = pfVar6[9];
          local_d4 = pfVar6[2];
          local_d0 = pfVar6[3];
          local_44 = pfVar6[6];
          local_40 = pfVar6[7];
          local_e4 = *pfVar6;
          local_e0 = pfVar6[1];
          local_84[0] = local_204;
          local_74 = local_200;
          FUN_00437570(&local_208,&local_e4,&local_44,&local_1ac,&local_f4,local_84);
          local_194 = pfVar6[unaff_EBX[4] * 6 + 2];
          pfVar1 = pfVar6 + unaff_EBX[4] * 6;
          local_190 = pfVar1[3];
          local_16c = pfVar1[8];
          local_168 = pfVar1[9];
          pfVar11 = &local_194;
          local_18c[0] = local_200;
          pfVar9 = &local_1bc;
          local_18c[1] = 0.0;
          pfVar8 = &local_1ac;
          local_15c = local_204;
          local_158 = 0;
          local_18c[4] = *pfVar1;
          local_178 = pfVar1[1];
          local_14c = pfVar1[6];
          local_148 = pfVar1[7];
          uVar10 = CONCAT44(local_18c,local_18c + 4);
        }
        else {
          local_1cc = (pfVar6[6] - *pfVar6) * fVar4 + *pfVar6;
          local_1c8 = (pfVar6[7] - pfVar6[1]) * fVar4 + pfVar6[1];
          local_1a4 = (pfVar1[6] - *pfVar1) * fVar4 + *pfVar1;
          local_1a0 = (pfVar1[7] - pfVar1[1]) * fVar4 + pfVar1[1];
          local_1e4 = (pfVar6[9] - pfVar6[3]) * fVar4 + pfVar6[3];
          local_204 = (pfVar1[9] - pfVar1[3]) * fVar4 + pfVar1[3];
          local_1dc = (*pfVar1 - *pfVar6) * fVar2 + *pfVar6;
          local_1d8 = (pfVar1[1] - pfVar6[1]) * fVar2 + pfVar6[1];
          local_1ec = (pfVar1[6] - pfVar6[6]) * fVar2 + pfVar6[6];
          local_1e8 = (pfVar1[7] - pfVar6[7]) * fVar2 + pfVar6[7];
          local_1e0 = pfVar6[2] - (pfVar1[2] - pfVar6[2]) * fVar2;
          local_200 = pfVar6[8] - (pfVar1[8] - pfVar6[8]) * fVar2;
          local_1fc = local_1dc + (local_1ec - local_1dc) * fVar4;
          local_1f8 = (local_1e8 - local_1d8) * fVar4 + local_1d8;
          local_114[1] = 1.0;
          local_18c[2] = 1.0;
          local_18c[3] = 1.0;
          local_c = 0x3f800000;
          local_c4 = pfVar6[2];
          local_c0 = pfVar6[3];
          local_24 = *pfVar6;
          local_20 = pfVar6[1];
          local_114[0] = local_1e0;
          local_8 = local_1e4;
          FUN_00437570(&local_208,&local_24,&local_1cc,&local_1dc,&local_c,local_114);
          local_174 = 0;
          local_170 = 0x3f800000;
          local_b4 = local_200;
          local_b0 = 0x3f800000;
          local_64 = pfVar6[8];
          local_60 = pfVar6[9];
          local_154 = 0;
          local_150 = local_1e4;
          local_164 = pfVar6[6];
          local_160 = pfVar6[7];
          FUN_00437570(&local_208,&local_1cc,&local_164,&local_1fc,&local_64,&local_174);
          local_34 = pfVar6[unaff_EBX[4] * 6 + 2];
          pfVar1 = pfVar6 + unaff_EBX[4] * 6;
          local_30 = pfVar1[3];
          local_134 = 0x3f800000;
          local_130 = local_204;
          local_144 = 0x3f800000;
          local_140 = 0;
          local_54 = local_1e0;
          local_50 = 0;
          local_a4 = *pfVar1;
          local_a0 = pfVar1[1];
          FUN_00437570(&local_208,&local_1dc,&local_1fc,&local_a4,&local_144,&local_34);
          iVar3 = unaff_EBX[4];
          local_124 = 0.0;
          local_120 = local_204;
          local_19c = pfVar6[iVar3 * 6 + 8];
          local_198 = pfVar6[iVar3 * 6 + 9];
          local_94[0] = local_200;
          local_94[1] = 0.0;
          local_14 = 0;
          local_10 = 0;
          local_104 = pfVar6[iVar3 * 6 + 6];
          local_100 = pfVar6[iVar3 * 6 + 7];
          pfVar11 = &local_124;
          uVar10 = CONCAT44(local_94,&local_1a4);
          pfVar9 = &local_1ec;
          pfVar8 = &local_1fc;
        }
        FUN_00437570(&local_208,pfVar8,pfVar9,uVar10,pfVar11);
        iVar5 = iVar5 + 1;
        pfVar6 = pfVar6 + 6;
        fVar4 = local_1f4;
        fVar2 = local_1f0;
      } while (iVar5 < *unaff_EBX);
    }
    local_20c = local_20c + 1;
    pfVar6 = pfVar6 + 6;
  } while (local_20c < unaff_EBX[1]);
  unaff_EBX[2] = local_208;
  return;
}

