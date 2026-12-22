// rea decompile_all
// name: FUN_004146f0
// address: 0x4146f0
// body: available
// range: 0x4146f0-0x41bec1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004146f0(void)

{
  float fVar1;
  ushort uVar2;
  float fVar3;
  float fVar4;
  undefined1 uVar5;
  float fVar6;
  float fVar7;
  char cVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  int in_ECX;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  float *pfVar15;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 extraout_ST0_01;
  float10 extraout_ST0_02;
  float10 extraout_ST0_03;
  float10 extraout_ST0_04;
  float10 extraout_ST0_05;
  float10 extraout_ST0_06;
  float10 extraout_ST0_07;
  float10 extraout_ST0_08;
  float10 extraout_ST0_09;
  float10 extraout_ST0_10;
  float10 extraout_ST0_11;
  float10 extraout_ST0_12;
  float10 extraout_ST0_13;
  float10 extraout_ST0_14;
  float10 extraout_ST0_15;
  float10 extraout_ST0_16;
  float10 extraout_ST0_17;
  float10 fVar16;
  float10 extraout_ST0_18;
  float10 extraout_ST0_19;
  float10 extraout_ST0_20;
  float10 extraout_ST0_21;
  float10 fVar17;
  float10 extraout_ST0_22;
  float10 extraout_ST0_23;
  float10 extraout_ST0_24;
  float10 extraout_ST0_25;
  float10 extraout_ST0_26;
  float10 extraout_ST0_27;
  float10 extraout_ST0_28;
  float10 extraout_ST0_29;
  float10 extraout_ST0_30;
  float10 extraout_ST0_31;
  float10 extraout_ST0_32;
  float10 extraout_ST0_33;
  float10 extraout_ST0_34;
  float10 extraout_ST0_35;
  float10 extraout_ST0_36;
  float10 extraout_ST0_37;
  float10 extraout_ST0_38;
  float10 extraout_ST0_39;
  float10 extraout_ST0_40;
  float10 extraout_ST0_41;
  float10 extraout_ST0_42;
  float10 extraout_ST0_43;
  float10 extraout_ST0_44;
  float10 extraout_ST0_45;
  float10 extraout_ST0_46;
  float10 extraout_ST0_47;
  float10 extraout_ST0_48;
  float10 extraout_ST0_49;
  float10 extraout_ST0_50;
  float10 extraout_ST0_51;
  float10 extraout_ST0_52;
  float10 extraout_ST0_53;
  float10 extraout_ST0_54;
  float10 extraout_ST0_55;
  float10 extraout_ST0_56;
  float10 extraout_ST0_57;
  float10 extraout_ST0_58;
  float10 extraout_ST0_59;
  float10 extraout_ST0_60;
  float10 extraout_ST0_61;
  float10 extraout_ST0_62;
  float10 extraout_ST0_63;
  float10 extraout_ST0_64;
  float10 extraout_ST0_65;
  float10 extraout_ST0_66;
  float10 extraout_ST0_67;
  float10 extraout_ST0_68;
  float10 extraout_ST0_69;
  float10 extraout_ST0_70;
  float10 extraout_ST0_71;
  float10 extraout_ST0_72;
  float10 extraout_ST0_73;
  float10 extraout_ST0_74;
  float10 extraout_ST0_75;
  float10 extraout_ST0_76;
  float10 extraout_ST0_77;
  float10 extraout_ST0_78;
  float10 extraout_ST0_79;
  float10 extraout_ST0_80;
  float10 extraout_ST0_81;
  float10 extraout_ST0_82;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  float10 extraout_ST1_01;
  float10 extraout_ST1_02;
  float10 extraout_ST1_03;
  float10 extraout_ST1_04;
  float10 extraout_ST1_05;
  float10 extraout_ST1_06;
  float10 extraout_ST1_07;
  float10 extraout_ST1_08;
  float10 extraout_ST1_09;
  float10 extraout_ST1_10;
  float10 extraout_ST1_11;
  float10 extraout_ST1_12;
  float10 extraout_ST1_13;
  float10 extraout_ST1_14;
  float10 extraout_ST1_15;
  float10 extraout_ST1_16;
  float10 extraout_ST1_17;
  float10 extraout_ST1_18;
  float10 extraout_ST1_19;
  float10 extraout_ST1_20;
  float10 extraout_ST1_21;
  float10 extraout_ST1_22;
  float10 extraout_ST1_23;
  float10 extraout_ST1_24;
  float10 extraout_ST1_25;
  float10 extraout_ST1_26;
  float10 extraout_ST1_27;
  float10 extraout_ST1_28;
  float10 extraout_ST1_29;
  float10 extraout_ST1_30;
  float10 extraout_ST1_31;
  float10 extraout_ST1_32;
  float10 extraout_ST1_33;
  float10 extraout_ST1_34;
  float10 extraout_ST1_35;
  float10 extraout_ST1_36;
  float10 extraout_ST1_37;
  float10 extraout_ST1_38;
  float10 extraout_ST1_39;
  float10 extraout_ST1_40;
  float10 extraout_ST1_41;
  float10 extraout_ST1_42;
  float10 extraout_ST1_43;
  float10 extraout_ST1_44;
  float10 extraout_ST1_45;
  float10 extraout_ST1_46;
  float10 extraout_ST1_47;
  float10 extraout_ST1_48;
  float10 extraout_ST1_49;
  float10 fVar18;
  undefined4 uVar19;
  float local_3c0;
  int local_3bc;
  float local_3b8;
  float local_3b4;
  float local_3b0;
  float local_3ac;
  float local_3a8;
  int local_3a4;
  int local_3a0;
  float local_39c;
  float local_398;
  float local_394;
  undefined4 *local_390;
  float local_38c;
  float fStack_388;
  float local_384;
  int local_380;
  int iStack_37c;
  int local_378;
  int local_374;
  int local_370;
  int iStack_36c;
  int iStack_364;
  int iStack_360;
  int local_35c;
  int local_358;
  int iStack_354;
  int iStack_350;
  int local_34c;
  int iStack_348;
  int iStack_344;
  undefined8 local_340;
  float local_338;
  int local_334;
  undefined8 local_330;
  undefined4 *local_328;
  undefined4 *local_324;
  undefined4 *local_320;
  float local_31c;
  float local_318;
  float local_314;
  float local_310;
  float local_30c;
  float local_308;
  float local_304;
  float local_300;
  float local_2fc;
  float local_2f8;
  float local_2f4;
  float local_2f0;
  float local_2ec;
  float local_2e8;
  float local_2e4;
  float local_2e0;
  float fStack_2dc;
  float fStack_2d8;
  float fStack_2d4;
  float fStack_2d0;
  float fStack_2cc;
  float fStack_2c8;
  float fStack_2c4;
  float fStack_2c0;
  float fStack_2bc;
  float fStack_2b8;
  float fStack_2b4;
  float fStack_2b0;
  float fStack_2ac;
  float fStack_2a8;
  float fStack_2a4;
  float fStack_2a0;
  int local_29c;
  undefined4 *local_298;
  undefined4 *local_294;
  undefined4 *local_290;
  undefined4 local_28c;
  undefined4 local_288;
  undefined4 local_284;
  undefined4 local_280;
  int local_27c;
  double local_278;
  undefined4 local_25c;
  float local_258;
  float fStack_254;
  double local_250;
  double local_248;
  float local_23c;
  float local_238;
  float local_234;
  float local_230;
  float local_22c;
  float local_228;
  float local_224;
  float local_220;
  float fStack_21c;
  float fStack_218;
  float fStack_214;
  float fStack_210;
  float fStack_20c;
  float fStack_208;
  float fStack_204;
  float fStack_200;
  float fStack_1fc;
  float fStack_1f8;
  float fStack_1f4;
  float fStack_1f0;
  float fStack_1ec;
  float fStack_1e8;
  float fStack_1e4;
  float fStack_1e0;
  float local_1dc;
  float local_1d8;
  float local_1d4;
  float local_1d0;
  float local_1cc;
  float local_1c8;
  float local_1c4;
  float local_1c0;
  float local_1b8;
  float local_1b4;
  float local_1b0;
  float local_1ac;
  float local_1a8;
  float local_1a4;
  float local_1a0;
  float local_19c;
  float fStack_198;
  float fStack_194;
  float fStack_190;
  float fStack_18c;
  float local_188;
  float local_184;
  float local_180;
  float local_17c;
  float fStack_178;
  float fStack_174;
  float fStack_170;
  float fStack_16c;
  float fStack_168;
  float fStack_164;
  float fStack_160;
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  float fStack_150;
  float fStack_14c;
  float local_148;
  float local_144;
  float local_140;
  float local_13c;
  float fStack_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  int iStack_128;
  int iStack_124;
  float fStack_120;
  float fStack_11c;
  float local_118;
  float local_114;
  float local_110;
  float local_10c;
  int iStack_108;
  float fStack_104;
  float fStack_100;
  int iStack_fc;
  float local_f8;
  float local_f4;
  float local_f0;
  float local_ec;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  int local_d8;
  float local_d4;
  float local_d0;
  int local_cc;
  float local_c8;
  int local_c4;
  int local_c0;
  float local_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  float local_8c;
  int iStack_88;
  int iStack_84;
  float fStack_80;
  float fStack_7c;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int iStack_68;
  int iStack_64;
  float fStack_60;
  float fStack_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  int iStack_48;
  int iStack_44;
  int iStack_40;
  int iStack_3c;
  double local_38;
  float local_20;
  
  if (*(int *)(in_ECX + 0xeec) == 4) {
    return;
  }
  if ((*(int *)(in_ECX + 0xee0) == 0) && (*(int *)(in_ECX + 0xeec) != 3)) {
    if ((*(int *)(in_ECX + 0xed8) < 1) || (*(int *)(in_ECX + 0xedc) < 0)) {
      cVar8 = FUN_0041faa0();
      if (cVar8 == '\0') {
        if (*(char *)(in_ECX + 0x1e8) == '\n') {
          local_340 = (double)CONCAT44(*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
                                       *(float *)(in_ECX + 0x1cc),
                                       *(float *)(in_ECX + 0x1c8) * 0.5 +
                                       *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc));
          FUN_00428ac0(&local_340,(float)*(int *)(*(int *)(in_ECX + 0xec4) + 0x24),0x42c80000,
                       *(undefined4 *)(in_ECX + 0x70),*(int *)(in_ECX + 0xec4));
          local_258 = *(float *)(in_ECX + 0x1c);
          fStack_254 = *(float *)(in_ECX + 0x20);
          iVar10 = *(int *)(in_ECX + 0x28);
          fVar3 = *(float *)(*(int *)(in_ECX + 0x1ec) + 4);
          local_398 = (float)(*(int *)(in_ECX + 0x1f0) >> 10);
          local_38c = -*(float *)(in_ECX + 0x1c) * 0.5;
          pfVar15 = (float *)(iVar10 + 0x1c0);
          fStack_388 = -*(float *)(in_ECX + 0x20) * 0.5;
          fVar1 = *(float *)(in_ECX + 0xc);
          fVar4 = *(float *)(in_ECX + 0x10) - *(float *)(in_ECX + 0x1cc) * 0.5;
          local_330 = (double)CONCAT44(fVar4,fVar1);
          local_3ac = fVar3;
          if (fVar3 != 0.0) {
            if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
              if (*(float *)(in_ECX + 0x24) == 0.0) {
                fStack_2bc = fVar1 + local_38c;
                fStack_2b8 = fVar4 + fStack_388;
                local_338 = local_258 + fStack_2bc;
                local_394 = fStack_254 + fStack_2b8;
                fStack_2b4 = local_338;
                fStack_2b0 = fStack_2b8;
                fStack_2ac = local_338;
                fStack_2a8 = local_394;
                fStack_2a4 = fStack_2bc;
                fStack_2a0 = local_394;
              }
              else {
                fVar1 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
                fVar17 = (float10)FUN_00401740(fVar1);
                local_3b4 = (float)fVar17;
                fVar17 = (float10)FUN_00401760(fVar1);
                FUN_00401790(local_3b4,(float)fVar17,(float)local_330,-(float)fVar17,local_3b4,
                             local_330._4_4_,0,0,0x3f800000);
                local_340 = (double)CONCAT44(fStack_388,local_38c);
                FUN_004017e0();
                fVar1 = local_38c + local_258;
                local_340 = (double)CONCAT44(fStack_388,fVar1);
                FUN_004017e0();
                fVar4 = fStack_388 + fStack_254;
                local_340 = (double)CONCAT44(fVar4,fVar1);
                FUN_004017e0();
                local_340 = (double)CONCAT44(fVar4,local_38c);
                FUN_004017e0();
              }
              fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              FUN_004019d0(fVar3,uVar2 & 0x80,uVar2 & 0x100,uVar2 & 0x10,local_398);
            }
            else {
              local_394 = fVar1 + local_38c;
              local_250 = (double)local_394;
              iStack_364 = (int)ROUND(local_394);
              local_3bc = FUN_004d4db0();
              local_338 = local_330._4_4_ + fStack_388;
              local_3bc = iStack_364 % local_3bc;
              local_248 = (double)local_338;
              iStack_344 = (int)ROUND(local_338);
              local_3a4 = FUN_004d4da0();
              local_3a4 = iStack_344 % local_3a4;
              if (local_3bc < 0) {
                iVar12 = FUN_004d4db0();
                local_3bc = local_3bc + iVar12;
              }
              if (local_3a4 < 0) {
                iVar12 = FUN_004d4da0();
                local_3a4 = local_3a4 + iVar12;
              }
              iStack_348 = (int)ROUND(local_258);
              local_334 = local_3bc + iStack_348;
              iStack_350 = (int)ROUND(fStack_254);
              local_3b0 = (float)(local_3a4 + iStack_350);
              iVar12 = FUN_004d4da0();
              if (iVar12 < (int)local_3b0) {
                iVar12 = FUN_004d4db0();
                if (iVar12 < local_334) {
                  local_278 = (double)local_3bc;
                  local_340 = (double)local_258;
                  iVar12 = FUN_004d4db0();
                  local_384 = (float)(((float10)iVar12 - extraout_ST1_13) / extraout_ST0_23);
                  local_330 = (double)local_3a4;
                  local_38 = (double)fStack_254;
                  iVar12 = FUN_004d4da0();
                  local_324 = (undefined4 *)(in_ECX + 0x4e);
                  local_390 = (undefined4 *)
                              (float)(((float10)iVar12 - extraout_ST1_14) / extraout_ST0_24);
                  FUN_00406030(local_390);
                  local_320 = (undefined4 *)(in_ECX + 0x46);
                  FUN_00406030(local_384);
                  local_298 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_390);
                  FUN_00406030(local_384);
                  FUN_00406030(local_390);
                  local_328 = (undefined4 *)(in_ECX + 0x3e);
                  FUN_00406030(local_390);
                  local_294 = (undefined4 *)(in_ECX + 0x36);
                  FUN_00406030(local_384);
                  local_290 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_390);
                  FUN_00406030(local_384);
                  FUN_00406030(local_390);
                  fStack_2bc = local_394;
                  fStack_2b8 = local_338;
                  fStack_158 = *(float *)(in_ECX + 0x42);
                  fStack_178 = *(float *)(in_ECX + 0x32);
                  local_390 = (undefined4 *)FUN_004d4db0();
                  fStack_154 = (float)local_29c;
                  fStack_174 = local_258;
                  fStack_2b4 = ((float)(int)local_390 + (float)local_250) - (float)local_278;
                  fStack_2b0 = (float)extraout_ST0_25;
                  local_390 = (undefined4 *)FUN_004d4db0();
                  fStack_2ac = (float)(((float10)(int)local_390 + extraout_ST1_15) - extraout_ST0_26
                                      );
                  local_390 = (undefined4 *)FUN_004d4da0();
                  fStack_150 = local_3b8;
                  fStack_170 = local_384;
                  fStack_2a8 = ((float)(int)local_390 + (float)local_248) - (float)local_330;
                  fStack_2a4 = (float)extraout_ST0_27;
                  local_390 = (undefined4 *)FUN_004d4da0();
                  fStack_14c = local_3b4;
                  fStack_16c = local_398;
                  fStack_2a0 = (float)(((float10)(int)local_390 + extraout_ST1_16) - extraout_ST0_28
                                      );
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  local_390 = (undefined4 *)FUN_004d4da0();
                  local_390 = (undefined4 *)FUN_004d4db0((float)(int)local_390);
                  FUN_00402210(fVar3,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc
                               ,local_3a4,(float)(int)local_390);
                  fVar1 = local_3ac;
                  local_3ac = (float)FUN_004d4db0();
                  fStack_178 = local_258;
                  fStack_158 = (float)local_29c;
                  fStack_2bc = (float)(((float10)(int)local_3ac + (float10)local_250) -
                                      (float10)local_278);
                  fStack_2b8 = local_338;
                  fStack_2b4 = (float)((float10)local_340 + (float10)local_250);
                  fStack_2b0 = local_338;
                  fStack_154 = (float)*local_320;
                  fStack_174 = (float)*local_294;
                  local_338 = fStack_2b4;
                  fStack_2ac = fStack_2b4;
                  local_3ac = (float)FUN_004d4da0();
                  fStack_150 = local_38c;
                  fStack_2a8 = ((float)(int)local_3ac + (float)local_248) - (float)local_330;
                  fVar17 = extraout_ST0_29;
                  fVar16 = extraout_ST1_17;
                  fStack_170 = (float)iVar12;
                  local_3ac = (float)FUN_004d4db0();
                  fStack_2a4 = (float)(((float10)(int)local_3ac + fVar17) - fVar16);
                  local_3ac = (float)FUN_004d4da0();
                  fStack_14c = local_3b8;
                  fStack_16c = local_384;
                  fStack_2a0 = (float)((extraout_ST0_30 + (float10)(int)local_3ac) - extraout_ST1_18
                                      );
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  local_3ac = (float)FUN_004d4da0();
                  iVar9 = FUN_004d4db0((float)(int)local_3ac);
                  local_3ac = (float)(local_334 - iVar9);
                  FUN_00402210(fVar1,(uint)local_39c & 0x100,(uint)local_39c & 0x10,0,local_3a4,
                               (float)(int)local_3ac);
                  fStack_2bc = local_394;
                  local_3ac = (float)FUN_004d4da0();
                  fStack_178 = local_398;
                  fStack_158 = local_3b4;
                  fStack_2b8 = ((float)(int)local_3ac + (float)local_248) - (float)local_330;
                  fVar16 = extraout_ST0_31;
                  local_3b4 = (float)FUN_004d4db0();
                  fStack_2b4 = ((float)(int)local_3b4 + (float)local_250) - (float)local_278;
                  fVar17 = extraout_ST0_32;
                  fVar18 = extraout_ST1_19;
                  local_3b4 = (float)FUN_004d4da0();
                  fStack_154 = local_3b8;
                  fStack_174 = local_384;
                  fStack_2b0 = (float)(((float10)(int)local_3b4 + fVar17) - fVar18);
                  fVar17 = extraout_ST0_33;
                  local_3b4 = (float)FUN_004d4db0();
                  fStack_170 = (float)local_27c;
                  fStack_150 = (float)local_25c;
                  fStack_2ac = (float)(((float10)(int)local_3b4 + fVar17) - extraout_ST0_34);
                  local_394 = (float)(extraout_ST1_20 + (float10)local_38);
                  fStack_2a4 = (float)fVar16;
                  fStack_14c = (float)*local_324;
                  fStack_16c = (float)*local_328;
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  fStack_2a8 = local_394;
                  fStack_2a0 = local_394;
                  iVar9 = FUN_004d4da0();
                  local_3b4 = (float)((int)local_3b0 - iVar9);
                  local_3b4 = (float)FUN_004d4db0((float)(int)local_3b4);
                  FUN_00402210(fVar1,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc
                               ,0,(float)(int)local_3b4);
                  local_3b4 = (float)FUN_004d4db0();
                  fStack_2bc = ((float)(int)local_3b4 + (float)local_250) - (float)local_278;
                  local_3b4 = (float)FUN_004d4da0();
                  fStack_158 = local_3b8;
                  fStack_178 = local_384;
                  fVar16 = (float10)local_330;
                  fStack_2b8 = (float)(((float10)(int)local_3b4 + (float10)local_248) - fVar16);
                  fStack_2b4 = local_338;
                  fVar17 = extraout_ST1_21;
                  local_3b4 = (float)FUN_004d4da0();
                  fStack_154 = local_38c;
                  fStack_2b0 = (float)(((float10)(int)local_3b4 + extraout_ST1_22) - fVar16);
                  fStack_2ac = (float)extraout_ST0_35;
                  fStack_2a8 = local_394;
                  fStack_150 = (float)*local_298;
                  fStack_170 = (float)*local_290;
                  fStack_174 = (float)iVar12;
                  iVar12 = FUN_004d4db0();
                  fStack_14c = (float)local_25c;
                  fStack_16c = (float)local_27c;
                  fStack_2a4 = (float)(((float10)iVar12 + extraout_ST1_23) - fVar17);
                  fStack_2a0 = (float)extraout_ST0_36;
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar10 = FUN_004d4da0();
                  iVar10 = FUN_004d4db0((float)((int)local_3b0 - iVar10));
                  FUN_00402210(fVar1,uVar2 & 0x100,uVar2 & 0x10,0,0,(float)(local_334 - iVar10));
                }
                else {
                  local_330 = (double)local_3a4;
                  local_38 = (double)fStack_254;
                  iVar9 = FUN_004d4da0();
                  local_324 = (undefined4 *)(in_ECX + 0x4e);
                  local_3b8 = (float)(((float10)iVar9 - extraout_ST1_24) / extraout_ST0_37);
                  FUN_00406030(local_3b8);
                  local_320 = (undefined4 *)(in_ECX + 0x46);
                  local_298 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_3b8);
                  local_328 = (undefined4 *)(in_ECX + 0x3e);
                  FUN_00406030(local_3b8);
                  local_294 = (undefined4 *)(in_ECX + 0x36);
                  local_290 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_3b8);
                  fStack_2bc = local_394;
                  fStack_2b8 = local_338;
                  iStack_48 = *(undefined4 *)(in_ECX + 0x42);
                  fStack_2b4 = local_258 + (float)local_250;
                  fStack_138 = *(float *)(in_ECX + 0x32);
                  fStack_2b0 = local_338;
                  iStack_44 = *local_320;
                  fStack_134 = (float)*local_294;
                  local_338 = fStack_2b4;
                  fStack_2ac = fStack_2b4;
                  local_38c = (float)FUN_004d4da0();
                  iVar12 = local_29c;
                  iStack_40 = local_29c;
                  fStack_130 = local_398;
                  fStack_2a8 = ((float)(int)local_38c + (float)local_248) - (float)local_330;
                  fStack_2a4 = (float)extraout_ST0_38;
                  iVar11 = FUN_004d4da0();
                  fStack_12c = local_3b4;
                  fStack_2a0 = (float)(((float10)iVar11 + extraout_ST1_25) - extraout_ST0_39);
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_38c = (float)local_334;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iStack_3c = iVar9;
                  local_29c = FUN_004d4da0();
                  FUN_00402210(fVar3,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc
                               ,local_3a4,local_38c,(float)local_29c);
                  fStack_2bc = local_394;
                  local_3ac = (float)FUN_004d4da0();
                  fStack_138 = local_3b4;
                  fVar16 = (float10)local_330;
                  fStack_2b8 = (float)(((float10)(int)local_3ac + (float10)local_248) - fVar16);
                  fStack_2b4 = local_338;
                  fVar17 = extraout_ST0_40;
                  iStack_48 = iVar9;
                  iVar9 = FUN_004d4da0();
                  iStack_44 = iVar12;
                  fStack_134 = local_398;
                  fStack_2b0 = (float)(((float10)iVar9 + extraout_ST1_26) - fVar16);
                  fStack_2ac = (float)extraout_ST0_41;
                  local_394 = (float)(extraout_ST1_26 + (float10)local_38);
                  iStack_40 = *local_298;
                  fStack_130 = (float)*local_290;
                  fStack_2a4 = (float)fVar17;
                  iStack_3c = *local_324;
                  fStack_12c = (float)*local_328;
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  fStack_2a8 = local_394;
                  fStack_2a0 = local_394;
                  iVar10 = FUN_004d4da0();
                  FUN_00402210(extraout_ECX_01,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,0,
                               local_38c,(float)((int)local_3b0 - iVar10));
                }
              }
              else {
                iVar12 = FUN_004d4db0();
                if (iVar12 < local_334) {
                  local_278 = (double)local_3bc;
                  local_340 = (double)local_258;
                  iVar9 = FUN_004d4db0();
                  local_320 = (undefined4 *)(in_ECX + 0x46);
                  local_3b8 = (float)(((float10)iVar9 - extraout_ST1_27) / extraout_ST0_42);
                  FUN_00406030(local_3b8);
                  local_324 = (undefined4 *)(in_ECX + 0x4e);
                  local_298 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_3b8);
                  local_294 = (undefined4 *)(in_ECX + 0x36);
                  FUN_00406030(local_3b8);
                  local_328 = (undefined4 *)(in_ECX + 0x3e);
                  local_290 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_3b8);
                  fStack_2bc = local_394;
                  fStack_2b8 = local_338;
                  iStack_88 = *(undefined4 *)(in_ECX + 0x42);
                  iStack_68 = *(undefined4 *)(in_ECX + 0x32);
                  local_38c = (float)FUN_004d4db0();
                  iVar12 = local_29c;
                  iStack_84 = local_29c;
                  fStack_2b4 = ((float)(int)local_38c + (float)local_250) - (float)local_278;
                  fStack_2b0 = (float)extraout_ST0_43;
                  fVar17 = extraout_ST1_28;
                  iStack_64 = iVar9;
                  iVar11 = FUN_004d4db0();
                  fStack_2ac = (float)(((float10)iVar11 + extraout_ST1_29) - extraout_ST0_44);
                  local_394 = fStack_254 + (float)local_248;
                  fStack_2a4 = (float)fVar17;
                  fStack_60 = local_398;
                  fStack_80 = local_3b4;
                  fStack_7c = (float)*local_324;
                  fStack_5c = (float)*local_328;
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (local_394 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_38c = (float)(int)local_3b0;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  fStack_2a8 = local_394;
                  fStack_2a0 = local_394;
                  local_29c = FUN_004d4db0(local_38c);
                  FUN_00402210(fVar3,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc
                               ,local_3a4,(float)local_29c);
                  local_3ac = (float)FUN_004d4db0();
                  iStack_88 = iVar12;
                  fVar17 = (float10)local_278;
                  fStack_2bc = (float)(((float10)(int)local_3ac + (float10)local_250) - fVar17);
                  fStack_2b8 = local_338;
                  fStack_2b4 = (float)((float10)local_340 + (float10)local_250);
                  fStack_2b0 = local_338;
                  iStack_84 = *local_320;
                  iStack_64 = *local_294;
                  fStack_2a8 = local_394;
                  fStack_80 = (float)*local_298;
                  fStack_60 = (float)*local_290;
                  local_338 = fStack_2b4;
                  fStack_2ac = fStack_2b4;
                  iStack_68 = iVar9;
                  iVar12 = FUN_004d4db0();
                  fStack_7c = local_3b4;
                  fStack_5c = local_398;
                  fStack_2a4 = (float)(((float10)iVar12 + extraout_ST1_30) - fVar17);
                  fStack_2a0 = (float)extraout_ST0_45;
                  fStack_1fc = (fStack_2bc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (fStack_2b8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (fStack_2b0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2ac - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (fStack_2a4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar10 = FUN_004d4db0(local_38c);
                  FUN_00402210(extraout_ECX_02,uVar2 & 0x100,uVar2 & 0x10,0,local_3a4,
                               (float)(local_334 - iVar10));
                }
                else {
                  fStack_2bc = local_394;
                  fStack_2b8 = local_338;
                  fStack_2b4 = local_258 + (float)local_250;
                  fStack_2b0 = local_338;
                  fStack_2a8 = fStack_254 + (float)local_248;
                  fStack_2a4 = local_394;
                  fStack_1fc = (local_394 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f8 = (local_338 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1f4 = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1f0 = (local_338 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1ec = (fStack_2b4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e8 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_1e4 = (local_394 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_1e0 = (fStack_2a8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  local_394 = fStack_2a8;
                  local_338 = fStack_2b4;
                  fStack_2ac = fStack_2b4;
                  fStack_2a0 = fStack_2a8;
                  FUN_00402210(fVar3,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,local_3a4,
                               (float)local_334,(float)(int)local_3b0);
                }
              }
            }
          }
        }
        else {
          local_3c0 = 0.0;
          if (*(char *)(in_ECX + 0x1e8) == '\0') {
            fVar1 = (float)*(int *)(in_ECX + 0x1f0) / (float)*(int *)(in_ECX + 500);
            fVar17 = (float10)FUN_00401740((fVar1 + fVar1) * 3.1415927);
            fVar17 = (float10)FUN_0041fa60((float)(fVar17 * (float10)8.0));
            local_3c0 = (float)fVar17;
          }
          local_38 = (double)local_3c0;
          local_340 = (double)CONCAT44((*(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
                                       *(float *)(in_ECX + 0x1cc)) - local_3c0,
                                       *(float *)(in_ECX + 0x1c8) * 0.5 +
                                       *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc));
          FUN_00428ac0(&local_340,(float)*(int *)(*(int *)(in_ECX + 0xec4) + 0x24),0x42c80000,
                       *(undefined4 *)(in_ECX + 0x70),*(int *)(in_ECX + 0xec4));
          fVar1 = *(float *)(in_ECX + 0xc);
          fVar3 = *(float *)(in_ECX + 0x10) - (float)local_38;
          iVar10 = *(int *)(in_ECX + 0x28);
          iVar12 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
          local_398 = (float)(*(int *)(in_ECX + 0x1f0) >> 10);
          local_330 = (double)CONCAT44(fVar3,fVar1);
          pfVar15 = (float *)(iVar10 + 0x1c0);
          local_27c = iVar12;
          if (iVar12 != 0) {
            if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
              if (*(float *)(in_ECX + 0x24) == 0.0) {
                fStack_2dc = *(float *)(in_ECX + 0x14) + fVar1;
                fStack_2d8 = *(float *)(in_ECX + 0x18) + fVar3;
                fStack_2d4 = *(float *)(in_ECX + 0x14) + fVar1 + *(float *)(in_ECX + 0x1c);
                fStack_2d0 = *(float *)(in_ECX + 0x18) + fVar3;
                fStack_2cc = *(float *)(in_ECX + 0x14) + fVar1 + *(float *)(in_ECX + 0x1c);
                fStack_2c8 = *(float *)(in_ECX + 0x18) + fVar3 + *(float *)(in_ECX + 0x20);
                fStack_2c4 = *(float *)(in_ECX + 0x14) + fVar1;
                fStack_2c0 = fVar3 + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
              }
              else {
                fVar1 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
                fVar17 = (float10)FUN_00401740(fVar1);
                local_3b4 = (float)fVar17;
                fVar17 = (float10)FUN_00401760(fVar1);
                FUN_00401790(local_3b4,(float)fVar17,(float)local_330,-(float)fVar17,local_3b4,
                             local_330._4_4_,0,0,0x3f800000);
                local_340 = *(double *)(in_ECX + 0x14);
                FUN_004017e0();
                local_340 = (double)CONCAT44(*(undefined4 *)(in_ECX + 0x18),
                                             *(float *)(in_ECX + 0x1c) + *(float *)(in_ECX + 0x14));
                FUN_004017e0();
                local_340 = (double)CONCAT44(*(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20),
                                             *(float *)(in_ECX + 0x1c) + *(float *)(in_ECX + 0x14));
                FUN_004017e0();
                local_340 = (double)CONCAT44(*(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20),
                                             *(undefined4 *)(in_ECX + 0x14));
                FUN_004017e0();
              }
              fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                           + _DAT_0062f554;
              uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              FUN_004019d0(iVar12,uVar2 & 0x80,uVar2 & 0x100,uVar2 & 0x10,local_398);
            }
            else {
              local_250 = (double)fVar1;
              iStack_360 = (int)ROUND(fVar1 + *(float *)(in_ECX + 0x14));
              local_3bc = FUN_004d4db0();
              local_248 = (double)local_330._4_4_;
              local_3bc = iStack_360 % local_3bc;
              iStack_36c = (int)ROUND(local_330._4_4_ + *(float *)(in_ECX + 0x18));
              local_3a4 = FUN_004d4da0();
              local_3a4 = iStack_36c % local_3a4;
              if (local_3bc < 0) {
                iVar9 = FUN_004d4db0();
                local_3bc = local_3bc + iVar9;
              }
              if (local_3a4 < 0) {
                iVar9 = FUN_004d4da0();
                local_3a4 = local_3a4 + iVar9;
              }
              iStack_37c = (int)ROUND(*(float *)(in_ECX + 0x1c));
              local_334 = local_3bc + iStack_37c;
              iStack_354 = (int)ROUND(*(float *)(in_ECX + 0x20));
              local_290 = (undefined4 *)(local_3a4 + iStack_354);
              iVar9 = FUN_004d4da0();
              if (iVar9 < (int)local_290) {
                iVar9 = FUN_004d4db0();
                if (iVar9 < local_334) {
                  local_278 = (double)local_3bc;
                  iVar9 = FUN_004d4db0();
                  local_3b8 = (float)(((float10)iVar9 - extraout_ST0_46) /
                                     (float10)*(float *)(in_ECX + 0x1c));
                  local_330 = (double)local_3a4;
                  iVar9 = FUN_004d4da0();
                  local_390 = (undefined4 *)(in_ECX + 0x4e);
                  local_3b0 = (float)(((float10)iVar9 - extraout_ST0_47) /
                                     (float10)*(float *)(in_ECX + 0x20));
                  FUN_00406030(local_3b0);
                  local_328 = (undefined4 *)(in_ECX + 0x46);
                  FUN_00406030(local_3b8);
                  local_294 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_3b0);
                  FUN_00406030(local_3b8);
                  FUN_00406030(local_3b0);
                  local_324 = (undefined4 *)(in_ECX + 0x3e);
                  FUN_00406030(local_3b0);
                  local_320 = (undefined4 *)(in_ECX + 0x36);
                  FUN_00406030(local_3b8);
                  local_298 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_3b0);
                  FUN_00406030(local_3b8);
                  FUN_00406030(local_3b0);
                  fStack_2dc = *(float *)(in_ECX + 0x14) + (float)local_250;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  fStack_168 = *(float *)(in_ECX + 0x42);
                  fStack_198 = *(float *)(in_ECX + 0x32);
                  local_3b0 = (float)FUN_004d4db0();
                  fStack_2d4 = (float)(((float10)*(float *)(in_ECX + 0x14) + extraout_ST1_31 +
                                       (float10)(int)local_3b0) - (float10)local_278);
                  fStack_164 = local_3ac;
                  fStack_194 = (float)local_29c;
                  fStack_2d0 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST0_48);
                  fVar17 = extraout_ST1_31;
                  local_3b0 = (float)FUN_004d4db0();
                  fStack_2cc = (float)(((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                       (float10)(int)local_3b0) - extraout_ST0_49);
                  local_3b0 = (float)FUN_004d4da0();
                  fStack_160 = local_384;
                  fStack_190 = local_3b8;
                  fStack_2c8 = (float)(((float10)*(float *)(in_ECX + 0x18) + extraout_ST0_50 +
                                       (float10)(int)local_3b0) - (float10)local_330);
                  fStack_2c4 = (float)((float10)*(float *)(in_ECX + 0x14) + extraout_ST1_32);
                  local_3b0 = (float)FUN_004d4da0();
                  fStack_2c0 = (float)(((float10)(int)local_3b0 +
                                       (float10)*(float *)(in_ECX + 0x18) + extraout_ST0_51) -
                                      extraout_ST1_33);
                  fStack_18c = local_3b4;
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  fStack_15c = (float)iVar9;
                  local_3b0 = (float)FUN_004d4da0();
                  local_3b0 = (float)FUN_004d4db0((float)(int)local_3b0);
                  FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,
                               (float)local_3bc,local_3a4,(float)(int)local_3b0);
                  iVar12 = local_27c;
                  local_27c = FUN_004d4db0();
                  fVar16 = (float10)local_250;
                  fStack_2dc = (float)(((float10)local_27c +
                                       (float10)*(float *)(in_ECX + 0x14) + fVar16) -
                                      (float10)local_278);
                  fStack_198 = (float)local_29c;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  fStack_168 = local_3ac;
                  fStack_2d4 = (float)((float10)*(float *)(in_ECX + 0x14) + fVar16 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fStack_2d0 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  fStack_164 = (float)*local_328;
                  fStack_194 = (float)*local_320;
                  fStack_2cc = (float)((float10)*(float *)(in_ECX + 0x14) + fVar16 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  local_3ac = (float)FUN_004d4da0();
                  fStack_160 = local_398;
                  fStack_190 = local_38c;
                  fStack_2c8 = (float)(((float10)*(float *)(in_ECX + 0x18) + extraout_ST0_52 +
                                       (float10)(int)local_3ac) - (float10)local_330);
                  fVar17 = extraout_ST1_34;
                  local_3ac = (float)FUN_004d4db0();
                  fStack_2c4 = (float)(((float10)(int)local_3ac +
                                       (float10)*(float *)(in_ECX + 0x14) + fVar16) - fVar17);
                  local_3ac = (float)FUN_004d4da0();
                  fStack_15c = local_384;
                  fStack_18c = local_3b8;
                  fStack_2c0 = (float)(((float10)(int)local_3ac +
                                       (float10)*(float *)(in_ECX + 0x18) + extraout_ST0_53) -
                                      extraout_ST1_35);
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  local_3ac = (float)FUN_004d4da0();
                  iVar11 = FUN_004d4db0((float)(int)local_3ac);
                  local_3ac = (float)(local_334 - iVar11);
                  FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,0,local_3a4,
                               (float)(int)local_3ac);
                  fStack_2dc = *(float *)(in_ECX + 0x14) + (float)local_250;
                  local_3ac = (float)FUN_004d4da0();
                  fStack_198 = local_3b4;
                  fStack_2d8 = ((float)(int)local_3ac + *(float *)(in_ECX + 0x18) + (float)local_248
                               ) - (float)local_330;
                  fVar16 = extraout_ST0_54;
                  fStack_168 = (float)iVar9;
                  iVar9 = FUN_004d4db0();
                  fStack_2d4 = (float)(((float10)*(float *)(in_ECX + 0x14) + fVar16 + (float10)iVar9
                                       ) - (float10)local_278);
                  fVar17 = extraout_ST1_36;
                  iVar9 = FUN_004d4da0();
                  fStack_164 = local_384;
                  fStack_194 = local_3b8;
                  fStack_2d0 = (float)(((float10)*(float *)(in_ECX + 0x18) + fVar17 + (float10)iVar9
                                       ) - extraout_ST1_37);
                  iVar9 = FUN_004d4db0();
                  fStack_2cc = (float)(((float10)*(float *)(in_ECX + 0x14) + fVar16 + (float10)iVar9
                                       ) - extraout_ST0_55);
                  fStack_190 = (float)local_25c;
                  fStack_160 = local_258;
                  fStack_2c8 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_38 +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_2c4 = (float)((float10)*(float *)(in_ECX + 0x14) + fVar16);
                  fStack_2c0 = (float)(extraout_ST1_38 + (float10)*(float *)(in_ECX + 0x18) +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_15c = (float)*local_390;
                  fStack_18c = (float)*local_324;
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar9 = FUN_004d4da0();
                  iVar9 = FUN_004d4db0((float)((int)local_290 - iVar9));
                  FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,
                               (float)local_3bc,0,(float)iVar9);
                  iVar9 = FUN_004d4db0();
                  fStack_2dc = ((float)iVar9 + *(float *)(in_ECX + 0x14) + (float)local_250) -
                               (float)local_278;
                  iVar9 = FUN_004d4da0();
                  fStack_168 = local_384;
                  fStack_198 = local_3b8;
                  fStack_2d8 = ((float)iVar9 + *(float *)(in_ECX + 0x18) + (float)local_248) -
                               (float)local_330;
                  fStack_2d4 = (float)((float10)*(float *)(in_ECX + 0x14) + extraout_ST1_39 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fVar17 = extraout_ST1_39;
                  iVar9 = FUN_004d4da0();
                  fStack_2d0 = (float)(((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_40 +
                                       (float10)iVar9) - extraout_ST0_56);
                  fStack_164 = local_398;
                  fStack_194 = local_38c;
                  fStack_2cc = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fStack_2c8 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_40 +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_160 = (float)*local_294;
                  fStack_190 = (float)*local_298;
                  iVar9 = FUN_004d4db0();
                  fStack_2c4 = (float)(((float10)iVar9 + (float10)*(float *)(in_ECX + 0x14) + fVar17
                                       ) - extraout_ST1_41);
                  fStack_15c = local_258;
                  fStack_18c = (float)local_25c;
                  fStack_2c0 = (float)(extraout_ST0_57 + (float10)*(float *)(in_ECX + 0x18) +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar10 = FUN_004d4da0();
                  iVar10 = FUN_004d4db0((float)((int)local_290 - iVar10));
                  FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,0,0,(float)(local_334 - iVar10));
                }
                else {
                  local_330 = (double)local_3a4;
                  iVar9 = FUN_004d4da0();
                  local_390 = (undefined4 *)(in_ECX + 0x4e);
                  local_3b8 = (float)(((float10)iVar9 - extraout_ST0_58) /
                                     (float10)*(float *)(in_ECX + 0x20));
                  FUN_00406030(local_3b8);
                  local_328 = (undefined4 *)(in_ECX + 0x46);
                  local_294 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_3b8);
                  local_324 = (undefined4 *)(in_ECX + 0x3e);
                  FUN_00406030(local_3b8);
                  local_320 = (undefined4 *)(in_ECX + 0x36);
                  local_298 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_3b8);
                  fVar1 = (float)local_250;
                  fStack_2dc = *(float *)(in_ECX + 0x14) + fVar1;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  iStack_108 = *(undefined4 *)(in_ECX + 0x42);
                  fStack_e8 = *(float *)(in_ECX + 0x32);
                  fStack_2d4 = *(float *)(in_ECX + 0x14) + fVar1 + *(float *)(in_ECX + 0x1c);
                  fStack_2d0 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  fStack_104 = (float)*local_328;
                  fStack_e4 = (float)*local_320;
                  fStack_2cc = *(float *)(in_ECX + 0x14) + fVar1 + *(float *)(in_ECX + 0x1c);
                  local_38c = (float)FUN_004d4da0();
                  fVar1 = local_3ac;
                  fStack_2c8 = (float)(((float10)*(float *)(in_ECX + 0x18) + extraout_ST0_59 +
                                       (float10)(int)local_38c) - (float10)local_330);
                  fStack_100 = local_3ac;
                  fStack_e0 = local_398;
                  fStack_2c4 = (float)((float10)*(float *)(in_ECX + 0x14) + extraout_ST1_42);
                  iVar11 = FUN_004d4da0();
                  fStack_dc = local_3b4;
                  fStack_2c0 = (float)(((float10)iVar11 +
                                       (float10)*(float *)(in_ECX + 0x18) + extraout_ST0_60) -
                                      extraout_ST1_43);
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_38c = (float)local_334;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iStack_fc = iVar9;
                  local_3ac = (float)FUN_004d4da0();
                  FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,
                               (float)local_3bc,local_3a4,local_38c,(float)(int)local_3ac);
                  fStack_2dc = *(float *)(in_ECX + 0x14) + (float)local_250;
                  local_3ac = (float)FUN_004d4da0();
                  fStack_e8 = local_3b4;
                  fStack_2d8 = ((float)(int)local_3ac + *(float *)(in_ECX + 0x18) + (float)local_248
                               ) - (float)local_330;
                  fStack_2d4 = (float)((float10)*(float *)(in_ECX + 0x14) + extraout_ST0_61 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fVar17 = extraout_ST0_61;
                  iStack_108 = iVar9;
                  iVar12 = FUN_004d4da0();
                  fStack_104 = fVar1;
                  fStack_e4 = local_398;
                  fStack_2d0 = (float)(((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_44 +
                                       (float10)iVar12) - extraout_ST0_62);
                  fStack_2cc = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fStack_2c8 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_44 +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_100 = (float)*local_294;
                  fStack_e0 = (float)*local_298;
                  fStack_2c4 = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17);
                  fStack_2c0 = (float)(extraout_ST1_44 + (float10)*(float *)(in_ECX + 0x18) +
                                      (float10)*(float *)(in_ECX + 0x20));
                  iStack_fc = *local_390;
                  fStack_dc = (float)*local_324;
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar10 = FUN_004d4da0();
                  FUN_00402210(extraout_ECX_03,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,0,
                               local_38c,(float)((int)local_290 - iVar10));
                }
              }
              else {
                iVar9 = FUN_004d4db0();
                if (iVar9 < local_334) {
                  local_278 = (double)local_3bc;
                  iVar9 = FUN_004d4db0();
                  local_328 = (undefined4 *)(in_ECX + 0x46);
                  local_3b8 = (float)(((float10)iVar9 - extraout_ST0_63) /
                                     (float10)*(float *)(in_ECX + 0x1c));
                  FUN_00406030(local_3b8);
                  local_390 = (undefined4 *)(in_ECX + 0x4e);
                  local_294 = (undefined4 *)(in_ECX + 0x4a);
                  FUN_00406030(local_3b8);
                  local_320 = (undefined4 *)(in_ECX + 0x36);
                  FUN_00406030(local_3b8);
                  local_324 = (undefined4 *)(in_ECX + 0x3e);
                  local_298 = (undefined4 *)(in_ECX + 0x3a);
                  FUN_00406030(local_3b8);
                  fStack_2dc = *(float *)(in_ECX + 0x14) + (float)local_250;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + (float)local_248;
                  fStack_b8 = *(float *)(in_ECX + 0x42);
                  iStack_128 = *(undefined4 *)(in_ECX + 0x32);
                  local_38c = (float)FUN_004d4db0();
                  fVar1 = local_3ac;
                  fStack_2d4 = (float)(((float10)*(float *)(in_ECX + 0x14) + extraout_ST1_45 +
                                       (float10)(int)local_38c) - (float10)local_278);
                  fStack_b4 = local_3ac;
                  fStack_2d0 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST0_64);
                  fVar17 = extraout_ST1_45;
                  iStack_124 = iVar9;
                  iVar11 = FUN_004d4db0();
                  fStack_2cc = (float)(((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                       (float10)iVar11) - extraout_ST0_65);
                  fStack_120 = local_398;
                  fStack_b0 = local_3b4;
                  fStack_2c8 = (float)((float10)*(float *)(in_ECX + 0x18) + extraout_ST1_46 +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_2c4 = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17);
                  fStack_2c0 = (float)(extraout_ST1_46 + (float10)*(float *)(in_ECX + 0x18) +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_ac = (float)*local_390;
                  fStack_11c = (float)*local_324;
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  local_38c = (float)(int)local_290;
                  local_3ac = (float)FUN_004d4db0(local_38c);
                  FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,
                               (float)local_3bc,local_3a4,(float)(int)local_3ac);
                  local_3ac = (float)FUN_004d4db0();
                  fVar17 = (float10)local_250;
                  fStack_2dc = (float)(((float10)(int)local_3ac +
                                       (float10)*(float *)(in_ECX + 0x14) + fVar17) -
                                      (float10)local_278);
                  fStack_b8 = fVar1;
                  fVar1 = (float)local_248;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + fVar1;
                  fStack_2d4 = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fStack_2d0 = *(float *)(in_ECX + 0x18) + fVar1;
                  fStack_b4 = (float)*local_328;
                  iStack_124 = *local_320;
                  fStack_2cc = (float)((float10)*(float *)(in_ECX + 0x14) + fVar17 +
                                      (float10)*(float *)(in_ECX + 0x1c));
                  fStack_2c8 = *(float *)(in_ECX + 0x18) + fVar1 + *(float *)(in_ECX + 0x20);
                  fStack_b0 = (float)*local_294;
                  fStack_120 = (float)*local_298;
                  iStack_128 = iVar9;
                  iVar12 = FUN_004d4db0();
                  fStack_2c4 = (float)(((float10)iVar12 +
                                       (float10)*(float *)(in_ECX + 0x14) + fVar17) -
                                      extraout_ST1_47);
                  fStack_ac = local_3b4;
                  fStack_11c = local_398;
                  fStack_2c0 = (float)(extraout_ST0_66 + (float10)*(float *)(in_ECX + 0x18) +
                                      (float10)*(float *)(in_ECX + 0x20));
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  iVar10 = FUN_004d4db0(local_38c);
                  FUN_00402210(extraout_ECX_04,uVar2 & 0x100,uVar2 & 0x10,0,local_3a4,
                               (float)(local_334 - iVar10));
                }
                else {
                  fStack_2c4 = (float)local_250;
                  fStack_2dc = *(float *)(in_ECX + 0x14) + fStack_2c4;
                  fVar1 = (float)local_248;
                  fStack_2d8 = *(float *)(in_ECX + 0x18) + fVar1;
                  fStack_2d4 = *(float *)(in_ECX + 0x14) + fStack_2c4 + *(float *)(in_ECX + 0x1c);
                  fStack_2d0 = *(float *)(in_ECX + 0x18) + fVar1;
                  fStack_2cc = *(float *)(in_ECX + 0x14) + fStack_2c4 + *(float *)(in_ECX + 0x1c);
                  fStack_2c8 = *(float *)(in_ECX + 0x18) + fVar1 + *(float *)(in_ECX + 0x20);
                  fStack_2c4 = *(float *)(in_ECX + 0x14) + fStack_2c4;
                  fStack_2c0 = fVar1 + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
                  fStack_21c = (fStack_2dc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_218 = (fStack_2d8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_214 = (fStack_2d4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_210 = (fStack_2d0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_20c = (fStack_2cc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_208 = (fStack_2c8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  fStack_204 = (fStack_2c4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac +
                               _DAT_0062f550;
                  fStack_200 = (fStack_2c0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) +
                               _DAT_00628ab0 + _DAT_0062f554;
                  uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                  FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,local_3a4,
                               (float)local_334,(float)(int)local_290);
                }
              }
            }
          }
        }
      }
      else {
        iVar10 = *(int *)(in_ECX + 0x28);
        iVar12 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
        local_38c = (float)(*(int *)(in_ECX + 0x1f0) >> 10);
        pfVar15 = (float *)(iVar10 + 0x1c0);
        fVar1 = *(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) +
                *(float *)(in_ECX + 0x1c8) * 0.5;
        fVar3 = *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
                *(float *)(in_ECX + 0x1cc) * 0.5;
        local_330 = (double)CONCAT44(fVar3,fVar1);
        local_38 = (double)fVar1;
        local_340 = (double)fVar3;
        local_3ac = (*(float *)(in_ECX + 0xc) - fVar1) + *(float *)(in_ECX + 0x14);
        local_3a8 = *(float *)(in_ECX + 0x18) + (*(float *)(in_ECX + 0x10) - fVar3);
        local_29c = iVar12;
        if (iVar12 != 0) {
          if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
            if (*(float *)(in_ECX + 0x24) == 0.0) {
              local_338 = local_3ac + fVar1;
              local_2f8 = local_3a8 + fVar3;
              local_2f4 = *(float *)(in_ECX + 0x1c) + local_338;
              local_2ec = *(float *)(in_ECX + 0x1c) + local_338;
              local_2e8 = *(float *)(in_ECX + 0x20) + local_2f8;
              local_2e0 = local_2f8 + *(float *)(in_ECX + 0x20);
              local_2fc = local_338;
              local_2f0 = local_2f8;
              local_2e4 = local_338;
            }
            else {
              local_3b4 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
              fVar17 = (float10)FUN_00401740(local_3b4);
              local_398 = (float)fVar17;
              fVar17 = (float10)FUN_00401760(local_3b4);
              fVar1 = (float)fVar17;
              local_20 = -fVar1;
              fVar3 = local_3ac * local_398;
              local_250 = (double)fVar3;
              local_2e4 = (float)local_38;
              local_2fc = local_3a8 * fVar1 + fVar3 + local_2e4;
              fVar4 = local_3a8 * local_398;
              local_38 = (double)fVar4;
              local_278 = (double)local_20;
              fVar6 = local_20 * local_3ac;
              local_248 = (double)fVar6;
              local_2e0 = (float)local_340;
              local_2f8 = fVar6 + fVar4 + local_2e0;
              fVar7 = *(float *)(in_ECX + 0x1c) + local_3ac;
              local_2f4 = fVar7 * local_398 + local_3a8 * fVar1 + local_2e4;
              local_2f0 = fVar7 * local_20 + fVar4 + local_2e0;
              fVar4 = *(float *)(in_ECX + 0x1c) + local_3ac;
              fVar7 = *(float *)(in_ECX + 0x20) + local_3a8;
              local_330 = (double)CONCAT44(fVar7,fVar4);
              local_2ec = fVar4 * local_398 + fVar7 * fVar1 + local_2e4;
              local_2e8 = fVar7 * local_398 + fVar4 * local_20 + local_2e0;
              fVar4 = local_3a8 + *(float *)(in_ECX + 0x20);
              local_340._0_4_ = SUB84((double)fVar7,0);
              local_340 = (double)CONCAT44(fVar4,(float)local_340);
              local_2e4 = fVar4 * fVar1 + fVar3 + local_2e4;
              local_2e0 = local_398 * fVar4 + fVar6 + local_2e0;
            }
            local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_004019d0(iVar12,uVar2 & 0x80,uVar2 & 0x100,uVar2 & 0x10,local_38c);
          }
          else {
            local_338 = fVar1 + local_3ac;
            local_248 = (double)local_338;
            local_358 = (int)ROUND(local_338);
            iVar9 = FUN_004d4db0();
            fVar1 = local_3a8 + (float)local_340;
            local_394 = (float)(local_358 % iVar9);
            local_250 = (double)fVar1;
            local_374 = (int)ROUND(fVar1);
            local_3a4 = FUN_004d4da0();
            local_3a4 = local_374 % local_3a4;
            if ((int)local_394 < 0) {
              iVar9 = FUN_004d4db0();
              local_394 = (float)((int)local_394 + iVar9);
            }
            if (local_3a4 < 0) {
              iVar9 = FUN_004d4da0();
              local_3a4 = local_3a4 + iVar9;
            }
            local_35c = (int)ROUND(*(float *)(in_ECX + 0x1c));
            local_334 = (int)local_394 + local_35c;
            local_380 = (int)ROUND(*(float *)(in_ECX + 0x20));
            local_390 = (undefined4 *)(local_3a4 + local_380);
            iVar9 = FUN_004d4da0();
            local_2f8 = fVar1;
            local_2f0 = fVar1;
            if (iVar9 < (int)local_390) {
              iVar9 = FUN_004d4db0();
              if (iVar9 < local_334) {
                local_330 = (double)(int)local_394;
                local_394 = (float)(int)local_394;
                iVar9 = FUN_004d4db0();
                local_3b0 = (float)(((float10)iVar9 - extraout_ST0) /
                                   (float10)*(float *)(in_ECX + 0x1c));
                local_278 = (double)local_3a4;
                iVar9 = FUN_004d4da0();
                local_290 = (undefined4 *)(in_ECX + 0x4e);
                local_39c = (float)(((float10)iVar9 - extraout_ST0_00) /
                                   (float10)*(float *)(in_ECX + 0x20));
                FUN_00406030(local_39c);
                local_294 = (undefined4 *)(in_ECX + 0x46);
                FUN_00406030(local_3b0);
                local_328 = (undefined4 *)(in_ECX + 0x4a);
                FUN_00406030(local_39c);
                FUN_00406030(local_3b0);
                FUN_00406030(local_39c);
                local_298 = (undefined4 *)(in_ECX + 0x3e);
                FUN_00406030(local_39c);
                local_320 = (undefined4 *)(in_ECX + 0x36);
                FUN_00406030(local_3b0);
                local_324 = (undefined4 *)(in_ECX + 0x3a);
                FUN_00406030(local_39c);
                FUN_00406030(local_3b0);
                FUN_00406030(local_39c);
                local_2fc = local_338;
                local_1a8 = *(float *)(in_ECX + 0x42);
                local_188 = *(float *)(in_ECX + 0x32);
                iVar9 = FUN_004d4db0();
                local_1a4 = local_3b8;
                local_184 = (float)local_27c;
                local_2f4 = ((float)iVar9 + (float)local_248) - (float)local_330;
                local_2f0 = (float)extraout_ST0_01;
                iVar9 = FUN_004d4db0();
                local_2ec = (float)(((float10)iVar9 + extraout_ST1) - extraout_ST0_02);
                iVar9 = FUN_004d4da0();
                local_1a0 = local_384;
                local_180 = local_3b0;
                local_2e8 = ((float)iVar9 + (float)local_250) - (float)local_278;
                local_2e4 = (float)extraout_ST0_03;
                iVar9 = FUN_004d4da0();
                local_19c = local_3ac;
                local_17c = local_38c;
                local_2e0 = (float)(((float10)iVar9 + extraout_ST1_00) - extraout_ST0_04);
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar9 = FUN_004d4da0();
                iVar9 = FUN_004d4db0((float)iVar9);
                FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,local_394,
                             local_3a4,(float)iVar9);
                iVar12 = local_29c;
                iVar9 = FUN_004d4db0();
                local_2ec = (float)local_248;
                local_188 = (float)local_27c;
                local_1a8 = local_3b8;
                local_2fc = ((float)iVar9 + local_2ec) - (float)local_330;
                local_2f4 = *(float *)(in_ECX + 0x1c) + local_2ec;
                local_1a4 = (float)*local_294;
                local_184 = (float)*local_320;
                local_2ec = *(float *)(in_ECX + 0x1c) + local_2ec;
                local_2f8 = fVar1;
                local_2f0 = fVar1;
                iVar9 = FUN_004d4da0();
                local_1a0 = local_398;
                local_180 = local_3b4;
                local_2e8 = ((float)iVar9 + (float)local_250) - (float)local_278;
                fVar17 = extraout_ST0_05;
                fVar16 = extraout_ST1_01;
                iVar9 = FUN_004d4db0();
                local_2e4 = (float)(((float10)iVar9 + fVar17) - fVar16);
                iVar9 = FUN_004d4da0();
                local_19c = local_384;
                local_17c = local_3b0;
                local_2e0 = (float)((extraout_ST0_06 + (float10)iVar9) - extraout_ST1_02);
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar9 = FUN_004d4da0();
                iVar9 = FUN_004d4db0((float)iVar9);
                FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,0,local_3a4,
                             (float)(local_334 - iVar9));
                local_2fc = local_338;
                iVar9 = FUN_004d4da0();
                local_188 = local_38c;
                local_1a8 = local_3ac;
                local_2f8 = ((float)iVar9 + (float)local_250) - (float)local_278;
                fVar16 = extraout_ST0_07;
                iVar9 = FUN_004d4db0();
                local_2f4 = ((float)iVar9 + (float)local_248) - (float)local_330;
                fVar17 = extraout_ST0_08;
                fVar18 = extraout_ST1_03;
                iVar9 = FUN_004d4da0();
                local_1a4 = local_384;
                local_184 = local_3b0;
                local_2f0 = (float)(((float10)iVar9 + fVar17) - fVar18);
                fVar17 = extraout_ST0_09;
                iVar9 = FUN_004d4db0();
                local_2ec = (float)(((float10)iVar9 + fVar17) - extraout_ST0_10);
                local_180 = local_258;
                local_1a0 = (float)local_25c;
                local_2e8 = (float)((float10)*(float *)(in_ECX + 0x20) + extraout_ST1_04);
                local_2e4 = (float)fVar16;
                local_2e0 = (float)(extraout_ST1_04 + (float10)*(float *)(in_ECX + 0x20));
                local_19c = (float)*local_290;
                local_17c = (float)*local_298;
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar9 = FUN_004d4da0();
                iVar9 = FUN_004d4db0((float)((int)local_390 - iVar9));
                FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,local_394,0,
                             (float)iVar9);
                iVar9 = FUN_004d4db0();
                local_2fc = ((float)iVar9 + (float)local_248) - (float)local_330;
                iVar9 = FUN_004d4da0();
                local_1a8 = local_384;
                local_188 = local_3b0;
                local_2f8 = ((float)iVar9 + (float)local_250) - (float)local_278;
                local_2f4 = (float)((float10)*(float *)(in_ECX + 0x1c) + extraout_ST0_11);
                fVar17 = extraout_ST0_11;
                fVar16 = extraout_ST1_05;
                iVar9 = FUN_004d4da0();
                local_1a4 = local_398;
                local_184 = local_3b4;
                local_2f0 = (float)(((float10)iVar9 + extraout_ST0_12) - extraout_ST1_06);
                local_2ec = (float)((float10)*(float *)(in_ECX + 0x1c) + fVar17);
                local_2e8 = (float)((float10)*(float *)(in_ECX + 0x20) + extraout_ST0_12);
                local_1a0 = (float)*local_328;
                local_180 = (float)*local_324;
                iVar9 = FUN_004d4db0();
                local_2e4 = (float)(((float10)iVar9 + extraout_ST1_07) - fVar16);
                local_19c = (float)local_25c;
                local_17c = local_258;
                local_2e0 = (float)(extraout_ST0_13 + (float10)*(float *)(in_ECX + 0x20));
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar10 = FUN_004d4da0();
                iVar10 = FUN_004d4db0((float)((int)local_390 - iVar10));
                FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,0,0,(float)(local_334 - iVar10));
              }
              else {
                local_278 = (double)local_3a4;
                iVar9 = FUN_004d4da0();
                local_290 = (undefined4 *)(in_ECX + 0x4e);
                local_384 = (float)(((float10)iVar9 - extraout_ST0_14) /
                                   (float10)*(float *)(in_ECX + 0x20));
                FUN_00406030(local_384);
                local_294 = (undefined4 *)(in_ECX + 0x46);
                local_328 = (undefined4 *)(in_ECX + 0x4a);
                FUN_00406030(local_384);
                local_298 = (undefined4 *)(in_ECX + 0x3e);
                FUN_00406030(local_384);
                local_320 = (undefined4 *)(in_ECX + 0x36);
                local_324 = (undefined4 *)(in_ECX + 0x3a);
                FUN_00406030(local_384);
                local_2fc = local_338;
                local_f8 = *(float *)(in_ECX + 0x42);
                local_58 = *(float *)(in_ECX + 0x32);
                local_2f4 = *(float *)(in_ECX + 0x1c) + (float)local_248;
                local_f4 = (float)*local_294;
                local_54 = (float)*local_320;
                local_2ec = (float)local_248 + *(float *)(in_ECX + 0x1c);
                iVar9 = FUN_004d4da0();
                fVar1 = local_3ac;
                local_f0 = local_3ac;
                local_50 = local_38c;
                local_2e8 = ((float)iVar9 + (float)local_250) - (float)local_278;
                local_2e4 = (float)extraout_ST0_15;
                iVar9 = FUN_004d4da0();
                local_ec = local_3b4;
                local_4c = local_398;
                local_2e0 = (float)(((float10)iVar9 + extraout_ST1_08) - extraout_ST0_16);
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_3ac = (float)local_334;
                local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                local_394 = (float)(int)local_394;
                iVar9 = FUN_004d4da0();
                FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,local_394,
                             local_3a4,local_3ac,(float)iVar9);
                local_2fc = local_338;
                iVar12 = FUN_004d4da0();
                local_f8 = local_3b4;
                local_58 = local_398;
                fVar16 = (float10)local_278;
                local_2f8 = (float)(((float10)iVar12 + (float10)local_250) - fVar16);
                local_2f4 = *(float *)(in_ECX + 0x1c) + (float)local_248;
                fVar17 = extraout_ST0_17;
                iVar12 = FUN_004d4da0();
                local_f4 = fVar1;
                local_54 = local_38c;
                local_2f0 = (float)(((float10)iVar12 + extraout_ST1_09) - fVar16);
                local_2ec = (float)((float10)*(float *)(in_ECX + 0x1c) + extraout_ST0_18);
                local_2e8 = (float)((float10)*(float *)(in_ECX + 0x20) + extraout_ST1_09);
                local_f0 = (float)*local_328;
                local_50 = (float)*local_324;
                local_2e4 = (float)fVar17;
                local_2e0 = (float)(extraout_ST1_09 + (float10)*(float *)(in_ECX + 0x20));
                local_ec = (float)*local_290;
                local_4c = (float)*local_298;
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar10 = FUN_004d4da0();
                FUN_00402210(extraout_ECX,uVar2 & 0x100,uVar2 & 0x10,local_394,0,local_3ac,
                             (float)((int)local_390 - iVar10));
              }
            }
            else {
              iVar9 = FUN_004d4db0();
              if (iVar9 < local_334) {
                local_330 = (double)(int)local_394;
                local_394 = (float)(int)local_394;
                iVar9 = FUN_004d4db0();
                local_294 = (undefined4 *)(in_ECX + 0x46);
                local_384 = (float)(((float10)iVar9 - extraout_ST0_19) /
                                   (float10)*(float *)(in_ECX + 0x1c));
                FUN_00406030(local_384);
                local_290 = (undefined4 *)(in_ECX + 0x4e);
                local_328 = (undefined4 *)(in_ECX + 0x4a);
                FUN_00406030(local_384);
                local_320 = (undefined4 *)(in_ECX + 0x36);
                FUN_00406030(local_384);
                local_298 = (undefined4 *)(in_ECX + 0x3e);
                local_324 = (undefined4 *)(in_ECX + 0x3a);
                FUN_00406030(local_384);
                local_2fc = local_338;
                local_118 = *(float *)(in_ECX + 0x42);
                local_98 = *(float *)(in_ECX + 0x32);
                iVar9 = FUN_004d4db0();
                fVar3 = local_3ac;
                local_114 = local_3ac;
                local_94 = local_3b4;
                local_2f4 = ((float)iVar9 + (float)local_248) - (float)local_330;
                local_2f0 = (float)extraout_ST0_20;
                fVar17 = extraout_ST1_10;
                iVar9 = FUN_004d4db0();
                local_2ec = (float)(((float10)iVar9 + extraout_ST1_11) - extraout_ST0_21);
                local_110 = local_398;
                local_2e8 = *(float *)(in_ECX + 0x20) + (float)local_250;
                local_2e4 = (float)fVar17;
                local_90 = local_38c;
                local_2e0 = (float)local_250 + *(float *)(in_ECX + 0x20);
                local_10c = (float)*local_290;
                local_8c = (float)*local_298;
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                local_3ac = (float)(int)local_390;
                iVar9 = FUN_004d4db0(local_3ac);
                FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,local_394,
                             local_3a4,(float)iVar9);
                iVar12 = FUN_004d4db0();
                fVar17 = (float10)local_248;
                local_118 = fVar3;
                local_98 = local_3b4;
                fVar16 = (float10)local_330;
                local_2fc = (float)(((float10)iVar12 + fVar17) - fVar16);
                local_2f4 = (float)((float10)*(float *)(in_ECX + 0x1c) + fVar17);
                local_114 = (float)*local_294;
                local_94 = (float)*local_320;
                local_2ec = (float)((float10)*(float *)(in_ECX + 0x1c) + fVar17);
                local_2e8 = *(float *)(in_ECX + 0x20) + (float)local_250;
                local_110 = (float)*local_328;
                local_90 = (float)*local_324;
                local_2f8 = fVar1;
                local_2f0 = fVar1;
                iVar12 = FUN_004d4db0();
                local_2e4 = (float)(((float10)iVar12 + extraout_ST1_12) - fVar16);
                local_10c = local_398;
                local_8c = local_38c;
                local_2e0 = (float)(extraout_ST0_22 + (float10)*(float *)(in_ECX + 0x20));
                local_23c = (local_2fc - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (local_2f8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (local_2f0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_2e4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar10 = FUN_004d4db0(local_3ac);
                FUN_00402210(extraout_ECX_00,uVar2 & 0x100,uVar2 & 0x10,0,local_3a4,
                             (float)(local_334 - iVar10));
              }
              else {
                local_2fc = local_338;
                local_2f4 = *(float *)(in_ECX + 0x1c) + (float)local_248;
                local_2ec = (float)local_248 + *(float *)(in_ECX + 0x1c);
                local_2e8 = *(float *)(in_ECX + 0x20) + (float)local_250;
                local_2e4 = local_338;
                local_2e0 = (float)local_250 + *(float *)(in_ECX + 0x20);
                local_23c = (local_338 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_238 = (fVar1 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_234 = (local_2f4 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_230 = (fVar1 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_22c = (local_2ec - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_228 = (local_2e8 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                local_224 = (local_338 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_220 = (local_2e0 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                            + _DAT_0062f554;
                uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,(float)(int)local_394,local_3a4,
                             (float)local_334,(float)(int)local_390);
              }
            }
          }
        }
      }
    }
    if (*(char *)(in_ECX + 0x552) == '\0') {
      return;
    }
    iVar10 = *(int *)(in_ECX + 0xec0) + -0x32;
    if (iVar10 < 1) {
      return;
    }
    iVar12 = FUN_004d4db0();
    local_330 = (double)CONCAT44(local_330._4_4_,
                                 (float)((extraout_ST0_67 * (float10)1.5 + (float10)1.0) *
                                        (float10)iVar12));
    iVar12 = FUN_004d4da0();
    pfVar15 = &local_3b8;
    local_3b8 = 0.0;
    local_330._4_4_ =
         (float)((extraout_ST0_68 * (float10)1.2000000476837158 + (float10)0.699999988079071) *
                (float10)iVar12);
    uVar13 = FUN_00403e50(0xff,(uint)(iVar10 * 0xff) / 0x32);
    uVar19 = *(undefined4 *)(in_ECX + 0x1088);
    iVar10 = *(int *)(in_ECX + 0x28) + 0x1c0;
    FUN_00401780(-(float)local_330 * 0.5,-local_330._4_4_ * 0.5);
    uVar14 = FUN_00401780(*(float *)(in_ECX + 0x1c0) + *(float *)(in_ECX + 0xc) +
                          *(float *)(in_ECX + 0x1c8) * 0.5,
                          *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10) +
                          *(float *)(in_ECX + 0x1cc) * 0.5);
    FUN_004035a0(uVar14,uVar19,iVar10,uVar13,pfVar15);
    return;
  }
  iVar10 = *(int *)(in_ECX + 0xee4);
  if (*(int *)(in_ECX + 0xeec) == 3) {
    if (0x4a < iVar10) {
      local_288 = 0xffffff;
      local_28c = 0xffffff;
      cVar8 = (char)(((0x4b - *(int *)(in_ECX + 0xee4)) * 0xff) / 0x4b) + -1;
      local_280 = CONCAT13(cVar8,0xffffff);
      local_284 = CONCAT13(cVar8,0xffffff);
      goto LAB_0041a1e9;
    }
    cVar8 = -1 - (char)((iVar10 * 0xff) / 0x4b);
  }
  else {
    if (iVar10 < 0x4b) {
      local_288 = 0xffffff;
      local_28c = 0xffffff;
      uVar5 = (undefined1)((*(int *)(in_ECX + 0xee4) * 0xff) / 0x4b);
      local_280 = CONCAT13(uVar5,0xffffff);
      local_284 = CONCAT13(uVar5,0xffffff);
      goto LAB_0041a1e9;
    }
    cVar8 = (char)(((iVar10 + -0x4b) * 0xff) / 0x4b);
  }
  local_284 = 0xffffffff;
  local_280 = 0xffffffff;
  local_28c = CONCAT13(cVar8,0xffffff);
  local_288 = CONCAT13(cVar8,0xffffff);
LAB_0041a1e9:
  iVar10 = *(int *)(in_ECX + 0x28);
  iVar12 = *(int *)(*(int *)(in_ECX + 0x1ec) + 4);
  local_398 = (float)(*(int *)(in_ECX + 0x1f0) >> 10);
  pfVar15 = (float *)(iVar10 + 0x1c0);
  if (iVar12 != 0) {
    local_27c = iVar12;
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) != 0) {
      local_3a0 = (int)ROUND(*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14));
      local_3bc = FUN_004d4db0();
      local_3bc = local_3a0 % local_3bc;
      local_34c = (int)ROUND(*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18));
      local_3a4 = FUN_004d4da0();
      local_3a4 = local_34c % local_3a4;
      if (local_3bc < 0) {
        iVar9 = FUN_004d4db0();
        local_3bc = local_3bc + iVar9;
      }
      if (local_3a4 < 0) {
        iVar9 = FUN_004d4da0();
        local_3a4 = local_3a4 + iVar9;
      }
      local_378 = (int)ROUND(*(float *)(in_ECX + 0x1c));
      local_334 = local_3bc + local_378;
      local_370 = (int)ROUND(*(float *)(in_ECX + 0x20));
      local_320 = (undefined4 *)(local_3a4 + local_370);
      iVar9 = FUN_004d4da0();
      if (iVar9 < (int)local_320) {
        iVar9 = FUN_004d4db0();
        if (iVar9 < local_334) {
          local_278 = (double)local_3bc;
          iVar9 = FUN_004d4db0();
          local_3b8 = (float)(((float10)iVar9 - extraout_ST0_69) /
                             (float10)*(float *)(in_ECX + 0x1c));
          local_330 = (double)local_3a4;
          iVar9 = FUN_004d4da0();
          local_390 = (undefined4 *)(in_ECX + 0x4e);
          local_3b0 = (float)(((float10)iVar9 - extraout_ST0_70) /
                             (float10)*(float *)(in_ECX + 0x20));
          FUN_00406030(local_3b0);
          local_324 = (undefined4 *)(in_ECX + 0x46);
          FUN_00406030(local_3b8);
          local_328 = (undefined4 *)(in_ECX + 0x4a);
          FUN_00406030(local_3b0);
          FUN_00406030(local_3b8);
          FUN_00406030(local_3b0);
          FUN_00406030(local_3b0);
          FUN_00406030(local_3b8);
          FUN_00406030(local_3b0);
          FUN_00406030(local_3b8);
          FUN_00406030(local_3b0);
          local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
          local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
          local_1b8 = *(float *)(in_ECX + 0x42);
          local_148 = (float)local_28c;
          local_3b0 = (float)FUN_004d4db0();
          local_314 = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)(int)local_3b0)
                      - (float)local_278;
          local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
          local_1b4 = local_3ac;
          local_144 = (float)local_29c;
          local_3b0 = (float)FUN_004d4db0();
          local_30c = (float)(((float10)*(float *)(in_ECX + 0xc) +
                               (float10)*(float *)(in_ECX + 0x14) + (float10)(int)local_3b0) -
                             extraout_ST0_71);
          local_3b0 = (float)FUN_004d4da0();
          local_1b0 = local_384;
          local_140 = local_3b8;
          local_308 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)(int)local_3b0
                      ) - (float)local_330;
          local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
          local_3b0 = (float)FUN_004d4da0();
          local_13c = local_3b4;
          local_300 = (float)(((float10)*(float *)(in_ECX + 0x10) +
                               (float10)*(float *)(in_ECX + 0x18) + (float10)(int)local_3b0) -
                             extraout_ST0_72);
          local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_1ac = (float)iVar9;
          local_3b0 = (float)FUN_004d4da0();
          local_3b0 = (float)FUN_004d4db0((float)(int)local_3b0);
          FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc,
                       local_3a4,(float)(int)local_3b0);
          iVar12 = local_27c;
          local_27c = FUN_004d4db0();
          local_31c = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)local_27c) -
                      (float)local_278;
          local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
          local_148 = (float)local_29c;
          local_1b8 = local_3ac;
          local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                      *(float *)(in_ECX + 0x1c);
          local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
          local_1b4 = (float)*local_324;
          local_144 = (float)local_288;
          local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                      *(float *)(in_ECX + 0x1c);
          local_3ac = (float)FUN_004d4da0();
          local_1b0 = local_398;
          local_140 = local_38c;
          local_308 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)(int)local_3ac
                      ) - (float)local_330;
          local_3ac = (float)FUN_004d4db0();
          local_304 = (float)(((float10)*(float *)(in_ECX + 0xc) +
                               (float10)*(float *)(in_ECX + 0x14) + (float10)(int)local_3ac) -
                             extraout_ST1_48);
          local_3ac = (float)FUN_004d4da0();
          local_1ac = local_384;
          local_13c = local_3b8;
          local_300 = (float)(((float10)*(float *)(in_ECX + 0x10) +
                               (float10)*(float *)(in_ECX + 0x18) + (float10)(int)local_3ac) -
                             extraout_ST0_73);
          local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_3ac = (float)FUN_004d4da0();
          iVar11 = FUN_004d4db0((float)(int)local_3ac);
          local_3ac = (float)(local_334 - iVar11);
          FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,0,local_3a4,
                       (float)(int)local_3ac);
          local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
          local_3ac = (float)FUN_004d4da0();
          local_148 = local_3b4;
          local_318 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)(int)local_3ac
                      ) - (float)local_330;
          local_1b8 = (float)iVar9;
          iVar9 = FUN_004d4db0();
          local_314 = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)iVar9) -
                      (float)local_278;
          iVar9 = FUN_004d4da0();
          local_1b4 = local_384;
          local_144 = local_3b8;
          local_310 = (float)(((float10)*(float *)(in_ECX + 0x10) +
                               (float10)*(float *)(in_ECX + 0x18) + (float10)iVar9) -
                             extraout_ST1_49);
          iVar9 = FUN_004d4db0();
          local_30c = (float)(((float10)*(float *)(in_ECX + 0xc) +
                               (float10)*(float *)(in_ECX + 0x14) + (float10)iVar9) -
                             extraout_ST0_74);
          local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                      *(float *)(in_ECX + 0x20);
          local_1b0 = local_258;
          local_140 = (float)local_25c;
          local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
          local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                      *(float *)(in_ECX + 0x20);
          local_1ac = (float)*local_390;
          local_13c = (float)local_280;
          local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar9 = FUN_004d4da0();
          iVar9 = FUN_004d4db0((float)((int)local_320 - iVar9));
          FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc,0,
                       (float)iVar9);
          iVar9 = FUN_004d4db0();
          local_31c = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)iVar9) -
                      (float)local_278;
          iVar9 = FUN_004d4da0();
          local_148 = local_3b8;
          local_1b8 = local_384;
          local_318 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)iVar9) -
                      (float)local_330;
          local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                      *(float *)(in_ECX + 0x1c);
          iVar9 = FUN_004d4da0();
          local_144 = local_38c;
          local_1b4 = local_398;
          local_310 = (float)(((float10)*(float *)(in_ECX + 0x10) +
                               (float10)*(float *)(in_ECX + 0x18) + (float10)iVar9) -
                             extraout_ST0_75);
          local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                      *(float *)(in_ECX + 0x1c);
          local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                      *(float *)(in_ECX + 0x20);
          local_1b0 = (float)*local_328;
          local_140 = (float)local_284;
          iVar9 = FUN_004d4db0();
          local_304 = (float)(((float10)*(float *)(in_ECX + 0xc) +
                               (float10)*(float *)(in_ECX + 0x14) + (float10)iVar9) -
                             extraout_ST0_76);
          local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                      *(float *)(in_ECX + 0x20);
          local_1ac = local_258;
          local_13c = (float)local_25c;
          local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar10 = FUN_004d4da0();
          iVar10 = FUN_004d4db0((float)((int)local_320 - iVar10));
          FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,0,0,(float)(local_334 - iVar10));
          return;
        }
        local_330 = (double)local_3a4;
        iVar9 = FUN_004d4da0();
        local_390 = (undefined4 *)(in_ECX + 0x4e);
        local_3b8 = (float)(((float10)iVar9 - extraout_ST0_77) / (float10)*(float *)(in_ECX + 0x20))
        ;
        FUN_00406030(local_3b8);
        local_324 = (undefined4 *)(in_ECX + 0x46);
        local_328 = (undefined4 *)(in_ECX + 0x4a);
        FUN_00406030(local_3b8);
        FUN_00406030(local_3b8);
        FUN_00406030(local_3b8);
        local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_d8 = *(undefined4 *)(in_ECX + 0x42);
        local_c8 = (float)local_28c;
        local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_d4 = (float)*local_324;
        local_c4 = local_288;
        local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_38c = (float)FUN_004d4da0();
        fVar1 = local_3ac;
        local_d0 = local_3ac;
        local_c0 = (int)local_398;
        local_308 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)(int)local_38c)
                    - (float)local_330;
        local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        iVar11 = FUN_004d4da0();
        local_bc = local_3b4;
        local_300 = (float)(((float10)*(float *)(in_ECX + 0x10) + (float10)*(float *)(in_ECX + 0x18)
                            + (float10)iVar11) - extraout_ST0_78);
        local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_38c = (float)local_334;
        local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_cc = iVar9;
        local_3ac = (float)FUN_004d4da0();
        FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc,
                     local_3a4,local_38c,(float)(int)local_3ac);
        local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        local_3ac = (float)FUN_004d4da0();
        local_c8 = local_3b4;
        local_318 = (*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + (float)(int)local_3ac)
                    - (float)local_330;
        local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_d8 = iVar9;
        iVar12 = FUN_004d4da0();
        local_d4 = fVar1;
        local_c4 = (int)local_398;
        local_310 = (float)(((float10)*(float *)(in_ECX + 0x10) + (float10)*(float *)(in_ECX + 0x18)
                            + (float10)iVar12) - extraout_ST0_79);
        local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_d0 = (float)*local_328;
        local_c0 = local_284;
        local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_cc = *local_390;
        local_bc = (float)local_280;
        local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        iVar10 = FUN_004d4da0();
        FUN_00402210(extraout_ECX_05,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,0,local_38c,
                     (float)((int)local_320 - iVar10));
        return;
      }
      iVar9 = FUN_004d4db0();
      if (iVar9 < local_334) {
        local_278 = (double)local_3bc;
        iVar9 = FUN_004d4db0();
        local_324 = (undefined4 *)(in_ECX + 0x46);
        local_3b8 = (float)(((float10)iVar9 - extraout_ST0_80) / (float10)*(float *)(in_ECX + 0x1c))
        ;
        FUN_00406030(local_3b8);
        local_390 = (undefined4 *)(in_ECX + 0x4e);
        local_328 = (undefined4 *)(in_ECX + 0x4a);
        FUN_00406030(local_3b8);
        FUN_00406030(local_3b8);
        FUN_00406030(local_3b8);
        local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_a8 = *(float *)(in_ECX + 0x42);
        local_78 = local_28c;
        local_38c = (float)FUN_004d4db0();
        fVar1 = local_3ac;
        local_314 = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)(int)local_38c) -
                    (float)local_278;
        local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_a4 = local_3ac;
        local_74 = iVar9;
        iVar11 = FUN_004d4db0();
        local_30c = (float)(((float10)*(float *)(in_ECX + 0xc) + (float10)*(float *)(in_ECX + 0x14)
                            + (float10)iVar11) - extraout_ST0_81);
        local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_70 = (int)local_398;
        local_a0 = local_3b4;
        local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
        local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_9c = (float)*local_390;
        local_6c = local_280;
        local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_38c = (float)(int)local_320;
        local_39c = (float)(uint)*(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_3ac = (float)FUN_004d4db0(local_38c);
        FUN_00402210(iVar12,(uint)local_39c & 0x100,(uint)local_39c & 0x10,(float)local_3bc,
                     local_3a4,(float)(int)local_3ac);
        local_3ac = (float)FUN_004d4db0();
        local_31c = (*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + (float)(int)local_3ac) -
                    (float)local_278;
        local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_a8 = fVar1;
        local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
        local_a4 = (float)*local_324;
        local_74 = local_288;
        local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
        ;
        local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_a0 = (float)*local_328;
        local_70 = local_284;
        local_78 = iVar9;
        iVar12 = FUN_004d4db0();
        local_304 = (float)(((float10)*(float *)(in_ECX + 0xc) + (float10)*(float *)(in_ECX + 0x14)
                            + (float10)iVar12) - extraout_ST0_82);
        local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                    *(float *)(in_ECX + 0x20);
        local_9c = local_3b4;
        local_6c = (int)local_398;
        local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        iVar10 = FUN_004d4db0(local_38c);
        FUN_00402210(extraout_ECX_06,uVar2 & 0x100,uVar2 & 0x10,0,local_3a4,
                     (float)(local_334 - iVar10));
        return;
      }
      local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
      local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
      local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(iVar12,uVar2 & 0x100,uVar2 & 0x10,(float)local_3bc,local_3a4,(float)local_334,
                   (float)(int)local_320);
      return;
    }
    if (*(float *)(in_ECX + 0x24) == 0.0) {
      local_31c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_318 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_314 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_310 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18);
      local_30c = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_308 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
      local_304 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
      local_300 = *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
    }
    else {
      fVar1 = (*(float *)(in_ECX + 0x24) * 3.1415927) / 180.0;
      fVar17 = (float10)FUN_00401740(fVar1);
      local_3b4 = (float)fVar17;
      fVar17 = (float10)FUN_00401760(fVar1);
      fVar1 = (float)fVar17;
      local_304 = *(float *)(in_ECX + 0xc);
      fVar4 = -fVar1;
      local_300 = *(float *)(in_ECX + 0x10);
      local_340._4_4_ = (float)((ulonglong)*(undefined8 *)(in_ECX + 0x14) >> 0x20);
      local_340._0_4_ = (float)*(undefined8 *)(in_ECX + 0x14);
      local_31c = fVar1 * local_340._4_4_ + local_3b4 * (float)local_340 + local_304;
      local_318 = fVar4 * (float)local_340 + local_3b4 * local_340._4_4_ + local_300;
      fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      local_314 = fVar1 * *(float *)(in_ECX + 0x18) + fVar3 * local_3b4 + local_304;
      local_310 = fVar3 * fVar4 + local_3b4 * *(float *)(in_ECX + 0x18) + local_300;
      fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c);
      fVar6 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
      local_30c = fVar1 * fVar6 + fVar3 * local_3b4 + local_304;
      local_308 = fVar3 * fVar4 + local_3b4 * fVar6 + local_300;
      fVar3 = *(float *)(in_ECX + 0x14);
      fVar6 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x20);
      local_340 = (double)CONCAT44(fVar6,fVar3);
      local_304 = fVar1 * fVar6 + local_3b4 * fVar3 + local_304;
      local_300 = local_300 + fVar3 * fVar4 + local_3b4 * fVar6;
    }
    local_1dc = (local_31c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_1d8 = (local_318 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                _DAT_0062f554;
    local_1d4 = (local_314 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_1d0 = (local_310 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                _DAT_0062f554;
    local_1cc = (local_30c - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_1c8 = (local_308 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                _DAT_0062f554;
    local_1c4 = (local_304 - *pfVar15 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_1c0 = (local_300 - *(float *)(iVar10 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                _DAT_0062f554;
    uVar2 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    FUN_004019d0(iVar12,uVar2 & 0x80,uVar2 & 0x100,uVar2 & 0x10,local_398);
  }
  return;
}

