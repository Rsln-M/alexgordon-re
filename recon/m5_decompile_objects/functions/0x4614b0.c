// rea decompile_all
// name: FUN_004614b0
// address: 0x4614b0
// body: available
// range: 0x4614b0-0x46fcdf inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004614b0(void)

{
  undefined4 *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  ushort uVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  int iVar26;
  int iVar27;
  undefined4 *puVar28;
  int iVar29;
  int iVar30;
  float fVar31;
  float fVar32;
  int in_ECX;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  undefined4 extraout_ECX_33;
  undefined4 extraout_ECX_34;
  float *pfVar33;
  float10 extraout_ST0;
  float10 extraout_ST0_00;
  float10 fVar34;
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
  float10 extraout_ST0_18;
  float10 extraout_ST0_19;
  float10 extraout_ST0_20;
  float10 extraout_ST0_21;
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
  float10 extraout_ST0_83;
  float10 extraout_ST0_84;
  float10 extraout_ST0_85;
  float10 extraout_ST0_86;
  float10 extraout_ST0_87;
  float10 extraout_ST0_88;
  float10 extraout_ST0_89;
  float10 extraout_ST0_90;
  float10 extraout_ST0_91;
  float10 extraout_ST0_92;
  float10 extraout_ST0_93;
  float10 extraout_ST0_94;
  float10 extraout_ST0_95;
  float10 extraout_ST0_96;
  float10 extraout_ST0_97;
  float10 extraout_ST0_98;
  float10 extraout_ST0_99;
  float10 extraout_ST0_x00100;
  float10 extraout_ST0_x00101;
  float10 extraout_ST0_x00102;
  float10 extraout_ST0_x00103;
  float10 extraout_ST0_x00104;
  float10 extraout_ST0_x00105;
  float10 extraout_ST0_x00106;
  float10 extraout_ST0_x00107;
  float10 extraout_ST0_x00108;
  float10 extraout_ST0_x00109;
  float10 extraout_ST0_x00110;
  float10 extraout_ST0_x00111;
  float10 extraout_ST0_x00112;
  float10 extraout_ST0_x00113;
  float10 extraout_ST0_x00114;
  float10 extraout_ST0_x00115;
  float10 extraout_ST0_x00116;
  float10 extraout_ST0_x00117;
  float10 extraout_ST0_x00118;
  float10 extraout_ST0_x00119;
  float10 extraout_ST0_x00120;
  float10 extraout_ST0_x00121;
  float10 extraout_ST0_x00122;
  float10 extraout_ST0_x00123;
  float10 extraout_ST0_x00124;
  float10 extraout_ST0_x00125;
  float10 extraout_ST0_x00126;
  float10 extraout_ST0_x00127;
  float10 extraout_ST0_x00128;
  float10 extraout_ST0_x00129;
  float10 extraout_ST0_x00130;
  float10 extraout_ST0_x00131;
  float10 extraout_ST0_x00132;
  float10 extraout_ST0_x00133;
  float10 extraout_ST0_x00134;
  float10 extraout_ST0_x00135;
  float10 extraout_ST0_x00136;
  float10 extraout_ST0_x00137;
  float10 extraout_ST0_x00138;
  float10 extraout_ST0_x00139;
  float10 extraout_ST0_x00140;
  float10 extraout_ST0_x00141;
  float10 extraout_ST0_x00142;
  float10 extraout_ST0_x00143;
  float10 extraout_ST0_x00144;
  float10 extraout_ST0_x00145;
  float10 extraout_ST0_x00146;
  float10 extraout_ST0_x00147;
  float10 extraout_ST0_x00148;
  float10 extraout_ST0_x00149;
  float10 extraout_ST0_x00150;
  float10 extraout_ST0_x00151;
  float10 extraout_ST0_x00152;
  float10 extraout_ST0_x00153;
  float10 extraout_ST0_x00154;
  float10 extraout_ST0_x00155;
  float10 extraout_ST0_x00156;
  float10 extraout_ST0_x00157;
  float10 extraout_ST0_x00158;
  float10 extraout_ST1;
  float10 extraout_ST1_00;
  float10 fVar35;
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
  float10 extraout_ST1_50;
  float10 extraout_ST1_51;
  float10 extraout_ST1_52;
  float10 extraout_ST1_53;
  float10 extraout_ST1_54;
  float10 extraout_ST1_55;
  float10 extraout_ST1_56;
  float10 extraout_ST1_57;
  float10 extraout_ST1_58;
  float10 extraout_ST1_59;
  float10 extraout_ST1_60;
  float10 extraout_ST1_61;
  float10 extraout_ST1_62;
  float10 extraout_ST1_63;
  float10 extraout_ST1_64;
  float10 extraout_ST1_65;
  float10 extraout_ST1_66;
  float10 extraout_ST1_67;
  float10 extraout_ST1_68;
  float10 extraout_ST1_69;
  float10 extraout_ST1_70;
  float10 extraout_ST1_71;
  float10 extraout_ST1_72;
  float10 extraout_ST1_73;
  float10 extraout_ST1_74;
  float10 extraout_ST1_75;
  float10 extraout_ST1_76;
  float10 extraout_ST1_77;
  float10 extraout_ST1_78;
  float10 extraout_ST1_79;
  float10 extraout_ST1_80;
  float10 extraout_ST1_81;
  float10 extraout_ST1_82;
  float10 extraout_ST1_83;
  float10 extraout_ST1_84;
  float10 extraout_ST1_85;
  float10 extraout_ST1_86;
  float10 extraout_ST1_87;
  float10 extraout_ST1_88;
  float10 extraout_ST1_89;
  float10 extraout_ST1_90;
  float10 extraout_ST1_91;
  float10 extraout_ST1_92;
  float10 extraout_ST1_93;
  float10 extraout_ST1_94;
  float10 extraout_ST1_95;
  float10 extraout_ST1_96;
  float10 extraout_ST1_97;
  float10 extraout_ST1_98;
  float10 fVar36;
  float10 fVar37;
  float local_6e8;
  int local_6e4;
  int local_6dc;
  float local_6d8;
  int local_6cc;
  undefined4 *local_624;
  int local_61c;
  undefined4 local_458 [4];
  undefined4 local_448;
  undefined4 local_444;
  undefined4 local_440;
  undefined4 local_43c;
  undefined4 *local_438;
  undefined4 *local_434;
  float local_430;
  undefined4 local_42c;
  float local_428;
  float local_424;
  float local_420;
  float local_41c;
  int local_418;
  int local_414;
  undefined4 local_410;
  undefined4 local_40c;
  int local_408;
  float local_404;
  float local_400;
  undefined4 local_3fc;
  float local_3f8;
  float local_3f4;
  float local_3f0;
  float local_3ec;
  float local_3e8;
  float local_3e4;
  float local_3e0;
  float local_3dc;
  float local_3d8;
  float local_3d4;
  float local_3d0;
  float local_3cc;
  float local_3c8;
  float local_3c4;
  float local_3c0;
  float local_3bc;
  int local_3b8;
  int local_3b4;
  undefined4 local_3b0;
  int local_3ac;
  int local_3a8;
  undefined4 local_3a4;
  undefined4 local_3a0;
  int local_39c;
  float local_398;
  float local_394;
  float local_390;
  float local_38c;
  int local_388;
  int local_384;
  undefined4 local_380;
  int local_37c;
  float local_378;
  float local_374;
  float local_370;
  float local_36c;
  int local_368;
  undefined4 local_364;
  undefined4 local_360;
  int local_35c;
  float local_358;
  float local_354;
  float local_350;
  float local_34c;
  float local_348;
  float local_344;
  float local_340;
  float local_33c;
  float local_338;
  float local_334;
  float local_330;
  float local_32c;
  float local_328;
  float local_324;
  float local_320;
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
  float local_2dc;
  float local_2d8;
  float local_2d4;
  float local_2d0;
  float local_2cc;
  float local_2c8;
  float local_2c4;
  float local_2c0;
  float local_2bc;
  float local_2b8;
  float local_2b4;
  float local_2b0;
  float local_2ac;
  float local_2a8;
  float local_2a4;
  float local_2a0;
  float local_29c;
  float local_298;
  float local_294;
  float local_290;
  float local_28c;
  float local_288;
  float local_284;
  float local_280;
  float local_27c;
  float local_278;
  float local_274;
  float local_270;
  float local_26c;
  float local_268;
  float local_264;
  float local_260;
  float local_25c;
  float local_258;
  float local_254;
  float local_250;
  float local_24c;
  undefined4 local_248;
  undefined4 local_244;
  undefined4 local_240;
  undefined4 local_23c;
  int local_238;
  float local_234;
  float local_230;
  int local_22c;
  float local_228;
  float local_224;
  undefined4 local_220;
  undefined4 local_21c;
  float local_218;
  float local_214;
  undefined4 *local_210;
  undefined4 *local_20c;
  int local_208;
  int local_204;
  undefined4 local_200;
  undefined4 local_1fc;
  int local_1f8;
  int local_1f4;
  undefined4 local_1f0;
  undefined4 local_1ec;
  undefined4 local_1e8;
  undefined4 local_1e4;
  undefined4 local_1e0;
  undefined4 local_1dc;
  int local_1d8;
  float local_1d4;
  float local_1d0;
  int local_1cc;
  int local_1c8;
  undefined4 local_1c4;
  undefined4 local_1c0;
  int local_1bc;
  undefined4 *local_1b8;
  undefined4 local_1b4;
  undefined4 local_1b0;
  undefined4 *local_1ac;
  undefined4 local_1a8;
  undefined4 local_1a4;
  undefined4 local_1a0;
  undefined4 local_19c;
  undefined4 local_198;
  undefined4 local_194;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  undefined4 local_184;
  undefined4 local_180;
  undefined4 local_17c;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 local_170;
  undefined4 local_16c;
  int local_168;
  int local_164;
  undefined4 local_160;
  undefined4 local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined4 local_150;
  undefined4 local_14c;
  int local_148;
  int local_144;
  undefined4 local_140;
  undefined4 local_13c;
  undefined4 local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  int local_128;
  float local_124;
  float local_120;
  int local_11c;
  int local_118;
  float local_114;
  float local_110;
  int local_10c;
  int local_108;
  int local_104;
  undefined4 local_100;
  undefined4 local_fc;
  float local_f8;
  undefined4 local_f4;
  undefined4 local_f0;
  float local_ec;
  float local_e8;
  undefined4 local_e4;
  undefined4 local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  float local_cc;
  int local_c8;
  int local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int local_b8;
  int local_b4;
  undefined4 local_b0;
  undefined4 local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  undefined4 local_94;
  undefined4 local_90;
  float local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  int local_68;
  float local_64;
  float local_60;
  int local_5c;
  int local_58;
  undefined4 local_54;
  undefined4 local_50;
  int local_4c;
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
  float local_14;
  float local_10;
  float local_c;
  
  iVar23 = *(int *)(in_ECX + 0x398);
  if ((iVar23 != 0) && (iVar23 != 1)) {
    if (iVar23 != 2) {
      FUN_00401000(4);
      fVar34 = (float10)FUN_00401760(((float)*(int *)(in_ECX + 0x394) * 3.1415927) / 1000.0);
      iVar23 = 0;
      do {
        puVar28 = (undefined4 *)
                  FUN_00403e50((int)ROUND((float)(((float10)0.5 + fVar34 * (float10)0.5) *
                                                 (float10)32.0)) & 0xff,0);
        local_458[iVar23] = *puVar28;
        iVar23 = iVar23 + 1;
      } while (iVar23 < 4);
      iVar27 = *(int *)(in_ECX + 0x218);
      iVar23 = *(int *)(iVar27 + 0x24);
      fVar2 = (float)iVar23;
      iVar29 = *(int *)(in_ECX + 0x28);
      pfVar33 = (float *)(iVar29 + 0x1c0);
      iVar26 = *(int *)(iVar27 + 0x28);
      fVar31 = (float)iVar26;
      fVar4 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + (float)*(int *)(in_ECX + 0x21c)
      ;
      fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
              (float)*(int *)(in_ECX + 0x220);
      if (iVar27 != 0) {
        puVar28 = (undefined4 *)(in_ECX + 0x32);
        if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
          fVar4 = fVar4 + 0.0;
          fVar3 = fVar3 + 0.0;
          local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
          local_284 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_280 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_27c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_278 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_274 = _DAT_0062f554 +
                      ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0;
          local_270 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_26c = _DAT_00628ab0 +
                      ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_004019d0(iVar27,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
        }
        else {
          fVar4 = fVar4 + 0.0;
          local_6e4 = FUN_004d4db0();
          fVar3 = fVar3 + 0.0;
          local_6e4 = (int)ROUND(fVar4) % local_6e4;
          local_6cc = FUN_004d4da0();
          local_6cc = (int)ROUND(fVar3) % local_6cc;
          if (local_6e4 < 0) {
            iVar20 = FUN_004d4db0();
            local_6e4 = local_6e4 + iVar20;
          }
          if (local_6cc < 0) {
            iVar20 = FUN_004d4da0();
            local_6cc = local_6cc + iVar20;
          }
          iVar21 = local_6e4 + (int)ROUND(fVar2);
          iVar20 = local_6cc + (int)ROUND(fVar31);
          iVar22 = FUN_004d4da0();
          if (iVar22 < iVar20) {
            iVar23 = FUN_004d4db0();
            if (iVar23 < iVar21) {
              FUN_00401000(4);
              FUN_00401000(4);
              fVar5 = (float)local_6e4;
              iVar23 = FUN_004d4db0();
              fVar32 = ((float)iVar23 - fVar5) / fVar2;
              fVar6 = (float)local_6cc;
              iVar23 = FUN_004d4da0();
              fVar31 = ((float)iVar23 - fVar6) / fVar31;
              FUN_00406030(fVar31);
              FUN_00406030(fVar32);
              FUN_00406030(fVar31);
              FUN_00406030(fVar32);
              FUN_00406030(fVar31);
              FUN_00406030(fVar31);
              FUN_00406030(fVar32);
              FUN_00406030(fVar31);
              FUN_00406030(fVar32);
              FUN_00406030(fVar31);
              local_418 = local_458[0];
              local_3f8 = (float)*puVar28;
              iVar22 = FUN_004d4db0();
              local_414 = iVar23;
              iVar24 = FUN_004d4db0();
              iVar25 = FUN_004d4da0();
              fVar34 = (float10)fVar3;
              fVar35 = (float10)iVar25 + fVar34;
              local_3f0 = fVar32;
              iVar25 = FUN_004d4da0();
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_280 = ((((float)iVar22 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                          _DAT_00628aac + _DAT_0062f550;
              local_27c = ((float)extraout_ST0_41 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_00628ab0 + _DAT_0062f554;
              local_278 = ((float)(((float10)iVar24 + extraout_ST1_27) - extraout_ST0_42) -
                          *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          _DAT_00628ab0 +
                          ((float)(fVar35 - (float10)local_6cc) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
              local_270 = ((float)extraout_ST1_28 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_26c = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_43) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar22 = FUN_004d4da0();
              iVar22 = FUN_004d4db0((float)iVar22);
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_44,local_6cc,
                           (float)iVar22);
              iVar22 = FUN_004d4db0();
              local_414 = local_458[1];
              fVar2 = fVar2 + fVar4;
              local_3f4 = *(float *)(in_ECX + 0x36);
              local_418 = iVar23;
              iVar23 = FUN_004d4da0();
              fVar34 = extraout_ST0_45;
              fVar35 = extraout_ST1_29;
              iVar24 = FUN_004d4db0();
              iVar25 = FUN_004d4da0();
              local_288 = _DAT_0062f550 +
                          _DAT_00628aac +
                          ((((float)iVar22 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_27c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          ((((float)iVar23 + fVar3) - fVar6) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
              local_270 = ((float)(((float10)iVar24 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548)
                          + _DAT_00628aac + _DAT_0062f550;
              local_26c = _DAT_00628ab0 +
                          ((float)((extraout_ST0_46 + (float10)iVar25) - extraout_ST1_30) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              local_3ec = fVar32;
              iVar23 = FUN_004d4da0();
              iVar23 = FUN_004d4db0((float)iVar23);
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,(float)(iVar21 - iVar23))
              ;
              iVar23 = FUN_004d4da0();
              fVar34 = extraout_ST0_47;
              iVar22 = FUN_004d4db0();
              fVar35 = extraout_ST0_48;
              fVar37 = extraout_ST1_31;
              iVar24 = FUN_004d4da0();
              fVar36 = extraout_ST0_49;
              local_3f4 = fVar32;
              iVar25 = FUN_004d4db0();
              fVar31 = (float)(extraout_ST1_32 + (float10)iVar26);
              local_40c = local_458[3];
              local_3ec = *(float *)(in_ECX + 0x3e);
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = ((((float)iVar23 + fVar3) - fVar6) -
                          _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_280 = ((((float)iVar22 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                          _DAT_00628aac + _DAT_0062f550;
              local_27c = ((float)(((float10)iVar24 + fVar35) - fVar37) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = ((float)(((float10)iVar25 + fVar36) - extraout_ST0_50) -
                          *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
              local_270 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
              ;
              local_26c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar23 = FUN_004d4da0();
              iVar23 = FUN_004d4db0((float)(iVar20 - iVar23));
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_51,0,
                           (float)iVar23);
              iVar23 = FUN_004d4db0();
              iVar26 = FUN_004d4da0();
              fVar35 = (float10)local_6cc;
              fVar36 = ((float10)iVar26 + (float10)fVar3) - fVar35;
              fVar34 = extraout_ST1_33;
              local_3f8 = fVar32;
              iVar26 = FUN_004d4da0();
              local_410 = local_458[2];
              local_3f0 = *(float *)(in_ECX + 0x3a);
              iVar22 = FUN_004d4db0();
              local_288 = _DAT_0062f550 +
                          _DAT_00628aac +
                          ((((float)iVar23 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 +
                          ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_27c = ((float)(((float10)iVar26 + extraout_ST1_34) - fVar35) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = ((float)extraout_ST0_52 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
              local_270 = ((float)(((float10)iVar22 + extraout_ST1_35) - fVar34) -
                          *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_26c = _DAT_00628ab0 +
                          ((float)extraout_ST0_53 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar23 = FUN_004d4da0();
              iVar23 = FUN_004d4db0((float)(iVar20 - iVar23));
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar21 - iVar23));
            }
            else {
              FUN_00401000(4);
              FUN_00401000(4);
              iVar23 = FUN_004d4da0();
              fVar31 = ((float)iVar23 - (float)local_6cc) / fVar31;
              FUN_00406030(fVar31);
              FUN_00406030(fVar31);
              FUN_00406030(fVar31);
              FUN_00406030(fVar31);
              local_1c8 = local_458[0];
              local_248 = *puVar28;
              fVar2 = fVar2 + fVar4;
              local_1c4 = local_458[1];
              local_244 = *(undefined4 *)(in_ECX + 0x36);
              iVar22 = FUN_004d4da0();
              iVar24 = FUN_004d4da0();
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_27c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          ((((float)iVar22 + fVar3) - (float)local_6cc) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
              local_270 = ((float)extraout_ST0_54 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_26c = _DAT_00628ab0 +
                          ((float)(((float10)iVar24 + extraout_ST1_36) - extraout_ST0_55) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
              local_6d8 = (float)iVar21;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              local_1bc = iVar23;
              iVar21 = FUN_004d4da0();
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,local_6d8,
                           (float)iVar21);
              local_6e8 = (float)FUN_004d4da0();
              fVar35 = (float10)local_6cc;
              fVar36 = ((float10)(int)local_6e8 + (float10)fVar3) - fVar35;
              fVar34 = extraout_ST0_56;
              local_1c8 = iVar23;
              iVar23 = FUN_004d4da0();
              local_1c0 = local_458[2];
              local_240 = *(undefined4 *)(in_ECX + 0x3a);
              local_1bc = local_458[3];
              local_23c = *(undefined4 *)(in_ECX + 0x3e);
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 +
                          ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_27c = ((float)(((float10)iVar23 + extraout_ST1_37) - fVar35) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = ((float)extraout_ST0_57 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          ((float)(extraout_ST1_37 + (float10)iVar26) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
              local_270 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
              ;
              local_26c = _DAT_00628ab0 +
                          ((float)(extraout_ST1_37 + (float10)iVar26) -
                          *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar23 = FUN_004d4da0();
              FUN_00402210(extraout_ECX_05,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,local_6d8
                           ,(float)(iVar20 - iVar23));
            }
          }
          else {
            iVar26 = FUN_004d4db0();
            if (iVar26 < iVar21) {
              FUN_00401000(4);
              FUN_00401000(4);
              iVar26 = FUN_004d4db0();
              fVar2 = ((float)iVar26 - (float)local_6e4) / fVar2;
              FUN_00406030(fVar2);
              FUN_00406030(fVar2);
              FUN_00406030(fVar2);
              FUN_00406030(fVar2);
              local_1e8 = local_458[0];
              local_168 = *puVar28;
              iVar22 = FUN_004d4db0();
              fVar34 = extraout_ST1_38;
              local_164 = iVar26;
              iVar24 = FUN_004d4db0();
              fVar31 = fVar31 + fVar3;
              local_1dc = local_458[3];
              local_15c = *(undefined4 *)(in_ECX + 0x3e);
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_280 = ((((float)iVar22 + fVar4) - (float)local_6e4) - *pfVar33 * _DAT_0062f548)
                          + _DAT_00628aac + _DAT_0062f550;
              local_27c = ((float)extraout_ST0_58 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_00628ab0 + _DAT_0062f554;
              local_278 = ((float)(((float10)iVar24 + extraout_ST1_39) - extraout_ST0_59) -
                          *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
              local_270 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
              ;
              local_26c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_6d8 = (float)iVar20;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar20 = FUN_004d4db0(local_6d8);
              FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_60,local_6cc,
                           (float)iVar20);
              local_6e8 = (float)FUN_004d4db0();
              fVar34 = (float10)local_6e4;
              local_1e4 = local_458[1];
              fVar35 = ((float10)(int)local_6e8 + (float10)fVar4) - fVar34;
              fVar2 = (float)((float10)iVar23 + (float10)fVar4);
              local_164 = *(undefined4 *)(in_ECX + 0x36);
              local_1e0 = local_458[2];
              local_160 = *(undefined4 *)(in_ECX + 0x3a);
              local_168 = iVar26;
              iVar23 = FUN_004d4db0();
              local_288 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33)
              ;
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_27c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
              local_270 = ((float)(((float10)iVar23 + extraout_ST1_40) - fVar34) -
                          *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_26c = _DAT_00628ab0 +
                          ((float)extraout_ST0_61 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              iVar23 = FUN_004d4db0(local_6d8);
              FUN_00402210(extraout_ECX_07,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                           (float)(iVar21 - iVar23));
            }
            else {
              local_288 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
              local_284 = _DAT_0062f554 +
                          _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
              local_280 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_27c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                          _DAT_0062f554;
              local_278 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                          _DAT_0062f550;
              local_274 = _DAT_0062f554 +
                          ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_00628ab0;
              local_270 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
              local_26c = _DAT_00628ab0 +
                          ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                          _DAT_0062f554;
              uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
              FUN_00402210(extraout_ECX_06,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                           (float)iVar21,(float)iVar20);
            }
          }
        }
      }
      iVar23 = *(int *)(in_ECX + 0x224);
      if (*(float *)(in_ECX + 0x388) == 0.0) {
        iVar26 = *(int *)(iVar23 + 0x24);
        fVar4 = (float)iVar26;
        iVar29 = *(int *)(in_ECX + 0x28);
        pfVar33 = (float *)(iVar29 + 0x1c0);
        iVar27 = *(int *)(iVar23 + 0x28);
        fVar3 = (float)iVar27;
        fVar2 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                (float)*(int *)(in_ECX + 0x228);
        fVar31 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                 (float)*(int *)(in_ECX + 0x22c);
        if (iVar23 != 0) {
          puVar28 = (undefined4 *)(in_ECX + 0x32);
          if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
            fVar2 = fVar2 + 0.0;
            fVar31 = fVar31 + 0.0;
            local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
            local_344 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_340 = ((fVar4 + fVar2) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_33c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_338 = ((fVar4 + fVar2) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_334 = _DAT_0062f554 +
                        ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0;
            local_330 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_32c = _DAT_00628ab0 +
                        ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_004019d0(iVar23,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
          }
          else {
            fVar2 = fVar2 + 0.0;
            local_6e4 = FUN_004d4db0();
            fVar31 = fVar31 + 0.0;
            local_6e4 = (int)ROUND(fVar2) % local_6e4;
            local_6cc = FUN_004d4da0();
            local_6cc = (int)ROUND(fVar31) % local_6cc;
            if (local_6e4 < 0) {
              iVar20 = FUN_004d4db0();
              local_6e4 = local_6e4 + iVar20;
            }
            if (local_6cc < 0) {
              iVar20 = FUN_004d4da0();
              local_6cc = local_6cc + iVar20;
            }
            iVar20 = local_6e4 + (int)ROUND(fVar4);
            iVar21 = local_6cc + (int)ROUND(fVar3);
            iVar22 = FUN_004d4da0();
            if (iVar22 < iVar21) {
              iVar26 = FUN_004d4db0();
              if (iVar26 < iVar20) {
                FUN_00401000(4);
                FUN_00401000(4);
                fVar5 = (float)local_6e4;
                iVar26 = FUN_004d4db0();
                fVar32 = ((float)iVar26 - fVar5) / fVar4;
                fVar6 = (float)local_6cc;
                iVar26 = FUN_004d4da0();
                fVar3 = ((float)iVar26 - fVar6) / fVar3;
                FUN_00406030(fVar3);
                FUN_00406030(fVar32);
                FUN_00406030(fVar3);
                FUN_00406030(fVar32);
                FUN_00406030(fVar3);
                FUN_00406030(fVar3);
                FUN_00406030(fVar32);
                FUN_00406030(fVar3);
                FUN_00406030(fVar32);
                FUN_00406030(fVar3);
                local_408 = *(undefined4 *)(in_ECX + 0x42);
                local_428 = (float)*puVar28;
                iVar22 = FUN_004d4db0();
                local_404 = (float)iVar26;
                iVar24 = FUN_004d4db0();
                iVar25 = FUN_004d4da0();
                fVar34 = (float10)fVar31;
                fVar35 = (float10)iVar25 + fVar34;
                local_420 = fVar32;
                iVar25 = FUN_004d4da0();
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_340 = ((((float)iVar22 + fVar2) - fVar5) - *pfVar33 * _DAT_0062f548) +
                            _DAT_00628aac + _DAT_0062f550;
                local_33c = ((float)extraout_ST0_62 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_00628ab0 + _DAT_0062f554;
                local_338 = ((float)(((float10)iVar24 + extraout_ST1_41) - extraout_ST0_63) -
                            *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            _DAT_00628ab0 +
                            ((float)(fVar35 - (float10)local_6cc) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
                local_330 = ((float)extraout_ST1_42 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_32c = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_64) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar22 = FUN_004d4da0();
                iVar22 = FUN_004d4db0((float)iVar22);
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_65,local_6cc,
                             (float)iVar22);
                iVar22 = FUN_004d4db0();
                fVar4 = fVar4 + fVar2;
                local_404 = *(float *)(in_ECX + 0x46);
                local_424 = *(float *)(in_ECX + 0x36);
                local_408 = iVar26;
                iVar26 = FUN_004d4da0();
                local_400 = local_6d8;
                local_420 = local_6e8;
                fVar34 = extraout_ST0_66;
                fVar35 = extraout_ST1_43;
                iVar24 = FUN_004d4db0();
                iVar25 = FUN_004d4da0();
                local_348 = _DAT_0062f550 +
                            _DAT_00628aac +
                            ((((float)iVar22 + fVar2) - fVar5) - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_33c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            ((((float)iVar26 + fVar31) - fVar6) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
                local_330 = ((float)(((float10)iVar24 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548
                            ) + _DAT_00628aac + _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((float)((extraout_ST0_67 + (float10)iVar25) - extraout_ST1_44) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                local_41c = fVar32;
                iVar26 = FUN_004d4da0();
                iVar26 = FUN_004d4db0((float)iVar26);
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                             (float)(iVar20 - iVar26));
                iVar26 = FUN_004d4da0();
                fVar36 = extraout_ST0_68;
                iVar22 = FUN_004d4db0();
                fVar35 = extraout_ST0_69;
                fVar37 = extraout_ST1_45;
                iVar24 = FUN_004d4da0();
                fVar34 = extraout_ST0_70;
                local_424 = fVar32;
                iVar25 = FUN_004d4db0();
                fVar3 = (float)(extraout_ST1_46 + (float10)iVar27);
                local_3fc = *(undefined4 *)(in_ECX + 0x4e);
                local_41c = *(float *)(in_ECX + 0x3e);
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = ((((float)iVar26 + fVar31) - fVar6) -
                            _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_340 = ((((float)iVar22 + fVar2) - fVar5) - *pfVar33 * _DAT_0062f548) +
                            _DAT_00628aac + _DAT_0062f550;
                local_33c = ((float)(((float10)iVar24 + fVar35) - fVar37) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_71) -
                            *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
                local_330 = ((float)fVar36 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_32c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar26 = FUN_004d4da0();
                iVar26 = FUN_004d4db0((float)(iVar21 - iVar26));
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_72,0,
                             (float)iVar26);
                iVar26 = FUN_004d4db0();
                iVar27 = FUN_004d4da0();
                fVar35 = (float10)local_6cc;
                fVar36 = ((float10)iVar27 + (float10)fVar31) - fVar35;
                fVar34 = extraout_ST1_47;
                local_428 = fVar32;
                iVar27 = FUN_004d4da0();
                local_404 = local_6d8;
                local_424 = local_6e8;
                local_400 = *(float *)(in_ECX + 0x4a);
                local_420 = *(float *)(in_ECX + 0x3a);
                iVar22 = FUN_004d4db0();
                local_348 = _DAT_0062f550 +
                            _DAT_00628aac +
                            ((((float)iVar26 + fVar2) - fVar5) - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 +
                            ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_33c = ((float)(((float10)iVar27 + extraout_ST1_48) - fVar35) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = ((float)extraout_ST0_73 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
                local_330 = ((float)(((float10)iVar22 + extraout_ST1_49) - fVar34) -
                            *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((float)extraout_ST0_74 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar26 = FUN_004d4da0();
                iVar26 = FUN_004d4db0((float)(iVar21 - iVar26));
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar20 - iVar26));
              }
              else {
                FUN_00401000(4);
                FUN_00401000(4);
                iVar26 = FUN_004d4da0();
                fVar3 = ((float)iVar26 - (float)local_6cc) / fVar3;
                FUN_00406030(fVar3);
                FUN_00406030(fVar3);
                FUN_00406030(fVar3);
                FUN_00406030(fVar3);
                local_238 = *(undefined4 *)(in_ECX + 0x42);
                fVar4 = fVar4 + fVar2;
                local_1a8 = *puVar28;
                local_234 = *(float *)(in_ECX + 0x46);
                local_1a4 = *(undefined4 *)(in_ECX + 0x36);
                iVar22 = FUN_004d4da0();
                local_230 = local_6e8;
                iVar24 = FUN_004d4da0();
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_33c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            ((((float)iVar22 + fVar31) - (float)local_6cc) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
                local_330 = ((float)extraout_ST0_75 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((float)(((float10)iVar24 + extraout_ST1_50) - extraout_ST0_76) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                local_22c = iVar26;
                iVar22 = FUN_004d4da0();
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                             (float)iVar20,(float)iVar22);
                iVar23 = FUN_004d4da0();
                fVar35 = (float10)local_6cc;
                fVar36 = ((float10)iVar23 + (float10)fVar31) - fVar35;
                fVar34 = extraout_ST0_77;
                local_238 = iVar26;
                iVar23 = FUN_004d4da0();
                local_234 = local_6e8;
                local_230 = *(float *)(in_ECX + 0x4a);
                local_1a0 = *(undefined4 *)(in_ECX + 0x3a);
                local_22c = *(undefined4 *)(in_ECX + 0x4e);
                local_19c = *(undefined4 *)(in_ECX + 0x3e);
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 +
                            ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_33c = ((float)(((float10)iVar23 + extraout_ST1_51) - fVar35) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = ((float)extraout_ST0_78 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            ((float)(extraout_ST1_51 + (float10)iVar27) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
                local_330 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((float)(extraout_ST1_51 + (float10)iVar27) -
                            *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar23 = FUN_004d4da0();
                FUN_00402210(extraout_ECX_08,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,
                             (float)iVar20,(float)(iVar21 - iVar23));
              }
            }
            else {
              iVar27 = FUN_004d4db0();
              if (iVar27 < iVar20) {
                FUN_00401000(4);
                FUN_00401000(4);
                iVar27 = FUN_004d4db0();
                fVar4 = ((float)iVar27 - (float)local_6e4) / fVar4;
                FUN_00406030(fVar4);
                FUN_00406030(fVar4);
                FUN_00406030(fVar4);
                FUN_00406030(fVar4);
                local_228 = *(float *)(in_ECX + 0x42);
                local_208 = *puVar28;
                iVar22 = FUN_004d4db0();
                local_224 = local_6e8;
                fVar34 = extraout_ST1_52;
                local_204 = iVar27;
                iVar24 = FUN_004d4db0();
                fVar3 = fVar3 + fVar31;
                local_21c = *(undefined4 *)(in_ECX + 0x4e);
                local_1fc = *(undefined4 *)(in_ECX + 0x3e);
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_340 = ((((float)iVar22 + fVar2) - (float)local_6e4) - *pfVar33 * _DAT_0062f548
                            ) + _DAT_00628aac + _DAT_0062f550;
                local_33c = ((float)extraout_ST0_79 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_00628ab0 + _DAT_0062f554;
                local_338 = ((float)(((float10)iVar24 + extraout_ST1_53) - extraout_ST0_80) -
                            *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
                local_330 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_32c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar22 = FUN_004d4db0((float)iVar21);
                FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_81,local_6cc,
                             (float)iVar22);
                iVar23 = FUN_004d4db0();
                fVar34 = (float10)local_6e4;
                local_228 = local_6e8;
                fVar35 = ((float10)iVar23 + (float10)fVar2) - fVar34;
                fVar2 = (float)((float10)iVar26 + (float10)fVar2);
                local_224 = *(float *)(in_ECX + 0x46);
                local_204 = *(undefined4 *)(in_ECX + 0x36);
                local_220 = *(undefined4 *)(in_ECX + 0x4a);
                local_200 = *(undefined4 *)(in_ECX + 0x3a);
                local_208 = iVar27;
                iVar23 = FUN_004d4db0();
                local_348 = _DAT_0062f550 +
                            _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_33c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
                local_330 = ((float)(((float10)iVar23 + extraout_ST1_54) - fVar34) -
                            *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((float)extraout_ST0_82 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                iVar23 = FUN_004d4db0((float)iVar21);
                FUN_00402210(extraout_ECX_10,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                             (float)(iVar20 - iVar23));
              }
              else {
                local_348 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
                local_344 = _DAT_0062f554 +
                            _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
                local_340 = ((fVar4 + fVar2) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_33c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                            _DAT_0062f554;
                local_338 = ((fVar4 + fVar2) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                            _DAT_0062f550;
                local_334 = _DAT_0062f554 +
                            ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_00628ab0;
                local_330 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
                local_32c = _DAT_00628ab0 +
                            ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                            _DAT_0062f554;
                uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
                FUN_00402210(extraout_ECX_09,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc
                             ,(float)iVar20,(float)iVar21);
              }
            }
          }
        }
      }
      else {
        iVar26 = *(int *)(in_ECX + 0x28);
        pfVar33 = (float *)(iVar26 + 0x1c0);
        fVar2 = 1.0 - *(float *)(in_ECX + 0x388) / 2000.0;
        if (iVar23 != 0) {
          local_48 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                     (float)*(int *)(in_ECX + 0x228) + 0.0;
          local_44 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                     (float)*(int *)(in_ECX + 0x22c) + 0.0;
          local_40 = (float)*(int *)(iVar23 + 0x24) + local_48;
          local_34 = local_44 + (float)*(int *)(iVar23 + 0x28);
          local_28 = _DAT_0062f550 + _DAT_00628aac + (local_48 - _DAT_0062f548 * *pfVar33);
          local_24 = _DAT_0062f554 +
                     _DAT_00628ab0 + (local_44 - _DAT_0062f54c * *(float *)(iVar26 + 0x1c4));
          local_20 = (local_40 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_1c = (local_44 - *(float *)(iVar26 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                     _DAT_0062f554;
          local_18 = (local_40 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_14 = _DAT_0062f554 +
                     (local_34 - *(float *)(iVar26 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_10 = (local_48 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_c = _DAT_00628ab0 + (local_34 - *(float *)(iVar26 + 0x1c4) * _DAT_0062f54c) +
                    _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_3c = local_44;
          local_38 = local_40;
          local_30 = local_48;
          local_2c = local_34;
          FUN_00402ac0(iVar23,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,
                       *(undefined4 *)(in_ECX + 900),fVar2,fVar2,fVar2 + 0.5,fVar2 + 0.5,1);
        }
      }
      FUN_00431710(*(undefined4 *)(in_ECX + 0x278));
      return;
    }
    iVar27 = *(int *)(in_ECX + 0x218);
    iVar23 = *(int *)(iVar27 + 0x24);
    fVar2 = (float)iVar23;
    iVar29 = *(int *)(in_ECX + 0x28);
    pfVar33 = (float *)(iVar29 + 0x1c0);
    iVar26 = *(int *)(iVar27 + 0x28);
    fVar31 = (float)iVar26;
    fVar4 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + (float)*(int *)(in_ECX + 0x21c);
    fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + (float)*(int *)(in_ECX + 0x220);
    if (iVar27 != 0) {
      puVar28 = (undefined4 *)(in_ECX + 0x32);
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
        fVar4 = fVar4 + 0.0;
        fVar3 = fVar3 + 0.0;
        local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
        local_324 = _DAT_0062f554 +
                    _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
        local_320 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_31c = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_318 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_314 = _DAT_0062f554 +
                    ((fVar3 + fVar31) - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
        local_310 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_30c = ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                    + _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_004019d0(iVar27,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
      }
      else {
        fVar4 = fVar4 + 0.0;
        local_6cc = FUN_004d4db0();
        fVar3 = fVar3 + 0.0;
        local_6cc = (int)ROUND(fVar4) % local_6cc;
        local_6e4 = FUN_004d4da0();
        local_6e4 = (int)ROUND(fVar3) % local_6e4;
        if (local_6cc < 0) {
          iVar20 = FUN_004d4db0();
          local_6cc = local_6cc + iVar20;
        }
        if (local_6e4 < 0) {
          iVar20 = FUN_004d4da0();
          local_6e4 = local_6e4 + iVar20;
        }
        iVar20 = local_6cc + (int)ROUND(fVar2);
        iVar21 = local_6e4 + (int)ROUND(fVar31);
        iVar22 = FUN_004d4da0();
        if (iVar22 < iVar21) {
          iVar23 = FUN_004d4db0();
          if (iVar23 < iVar20) {
            FUN_00401000(4);
            FUN_00401000(4);
            fVar5 = (float)local_6cc;
            iVar23 = FUN_004d4db0();
            fVar32 = ((float)iVar23 - fVar5) / fVar2;
            fVar6 = (float)local_6e4;
            iVar23 = FUN_004d4da0();
            fVar31 = ((float)iVar23 - fVar6) / fVar31;
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            local_624 = (undefined4 *)(in_ECX + 0x4a);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            local_448 = *(undefined4 *)(in_ECX + 0x42);
            local_3e8 = (float)*puVar28;
            iVar23 = FUN_004d4db0();
            iVar22 = FUN_004d4db0();
            iVar24 = FUN_004d4da0();
            fVar34 = (float10)fVar3;
            fVar35 = (float10)iVar24 + fVar34;
            local_3e0 = fVar32;
            iVar24 = FUN_004d4da0();
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = ((((float)iVar23 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_31c = ((float)extraout_ST0 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0 + _DAT_0062f554;
            local_318 = ((float)(((float10)iVar22 + extraout_ST1) - extraout_ST0_00) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        _DAT_00628ab0 +
                        ((float)(fVar35 - (float10)local_6e4) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_310 = ((float)extraout_ST1_00 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_30c = ((float)(((float10)iVar24 + fVar34) - extraout_ST0_01) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)iVar23);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_02,local_6e4,
                         (float)iVar23);
            iVar23 = FUN_004d4db0();
            fVar2 = fVar2 + fVar4;
            local_444 = *(undefined4 *)(in_ECX + 0x46);
            local_3e4 = *(float *)(in_ECX + 0x36);
            iVar22 = FUN_004d4da0();
            fVar34 = extraout_ST0_03;
            fVar35 = extraout_ST1_01;
            iVar24 = FUN_004d4db0();
            iVar25 = FUN_004d4da0();
            local_328 = _DAT_0062f550 +
                        _DAT_00628aac +
                        ((((float)iVar23 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_31c = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_318 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        ((((float)iVar22 + fVar3) - fVar6) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_310 = ((float)(((float10)iVar24 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_30c = ((float)((extraout_ST0_04 + (float10)iVar25) - extraout_ST1_02) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            local_3dc = fVar32;
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)iVar23);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,local_6e4,(float)(iVar20 - iVar23));
            iVar23 = FUN_004d4da0();
            fVar36 = extraout_ST0_05;
            iVar22 = FUN_004d4db0();
            fVar34 = extraout_ST0_06;
            fVar37 = extraout_ST1_03;
            iVar24 = FUN_004d4da0();
            fVar35 = extraout_ST0_07;
            local_3e4 = fVar32;
            iVar25 = FUN_004d4db0();
            fVar31 = (float)(extraout_ST1_04 + (float10)iVar26);
            local_43c = *(undefined4 *)(in_ECX + 0x4e);
            local_3dc = *(float *)(in_ECX + 0x3e);
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 +
                        ((((float)iVar23 + fVar3) - fVar6) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = ((((float)iVar22 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_31c = ((float)(((float10)iVar24 + fVar34) - fVar37) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_318 = ((float)(((float10)iVar25 + fVar35) - extraout_ST0_08) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_310 = ((float)fVar36 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)(iVar21 - iVar23));
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_09,0,(float)iVar23)
            ;
            iVar23 = FUN_004d4db0();
            iVar26 = FUN_004d4da0();
            fVar35 = (float10)local_6e4;
            fVar36 = ((float10)iVar26 + (float10)fVar3) - fVar35;
            fVar34 = extraout_ST1_05;
            local_3e8 = fVar32;
            iVar26 = FUN_004d4da0();
            local_440 = *local_624;
            local_3e0 = *(float *)(in_ECX + 0x3a);
            iVar22 = FUN_004d4db0();
            local_328 = _DAT_0062f550 +
                        _DAT_00628aac +
                        ((((float)iVar23 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4))
            ;
            local_320 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_31c = ((float)(((float10)iVar26 + extraout_ST1_06) - fVar35) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_318 = ((float)extraout_ST0_10 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_310 = ((float)(((float10)iVar22 + extraout_ST1_07) - fVar34) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = ((float)extraout_ST0_11 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)(iVar21 - iVar23));
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar20 - iVar23));
          }
          else {
            FUN_00401000(4);
            FUN_00401000(4);
            iVar23 = FUN_004d4da0();
            fVar31 = ((float)iVar23 - (float)local_6e4) / fVar31;
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            local_158 = *(undefined4 *)(in_ECX + 0x42);
            fVar2 = fVar2 + fVar4;
            local_188 = *puVar28;
            local_154 = *(undefined4 *)(in_ECX + 0x46);
            local_184 = *(undefined4 *)(in_ECX + 0x36);
            iVar23 = FUN_004d4da0();
            iVar22 = FUN_004d4da0();
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_31c = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_318 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        ((((float)iVar23 + fVar3) - (float)local_6e4) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_310 = ((float)extraout_ST0_12 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_30c = ((float)(((float10)iVar22 + extraout_ST1_08) - extraout_ST0_13) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            local_6e8 = (float)iVar20;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)local_6cc,local_6e4,local_6e8,
                         (float)iVar23);
            iVar23 = FUN_004d4da0();
            fVar35 = (float10)local_6e4;
            fVar36 = ((float10)iVar23 + (float10)fVar3) - fVar35;
            fVar34 = extraout_ST0_14;
            iVar23 = FUN_004d4da0();
            local_150 = *(undefined4 *)(in_ECX + 0x4a);
            local_180 = *(undefined4 *)(in_ECX + 0x3a);
            local_14c = *(undefined4 *)(in_ECX + 0x4e);
            local_17c = *(undefined4 *)(in_ECX + 0x3e);
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4))
            ;
            local_320 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_31c = ((float)(((float10)iVar23 + extraout_ST1_09) - fVar35) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_318 = ((float)extraout_ST0_15 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        ((float)(extraout_ST1_09 + (float10)iVar26) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_310 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = ((float)(extraout_ST1_09 + (float10)iVar26) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            FUN_00402210(extraout_ECX,uVar16 & 0x100,uVar16 & 0x10,(float)local_6cc,0,local_6e8,
                         (float)(iVar21 - iVar23));
          }
        }
        else {
          iVar26 = FUN_004d4db0();
          if (iVar26 < iVar20) {
            FUN_00401000(4);
            FUN_00401000(4);
            iVar26 = FUN_004d4db0();
            fVar2 = ((float)iVar26 - (float)local_6cc) / fVar2;
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            local_198 = *(undefined4 *)(in_ECX + 0x42);
            local_178 = *puVar28;
            iVar26 = FUN_004d4db0();
            fVar34 = extraout_ST1_10;
            iVar22 = FUN_004d4db0();
            fVar31 = fVar31 + fVar3;
            local_18c = *(undefined4 *)(in_ECX + 0x4e);
            local_16c = *(undefined4 *)(in_ECX + 0x3e);
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = ((((float)iVar26 + fVar4) - (float)local_6cc) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_31c = ((float)extraout_ST0_16 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0 + _DAT_0062f554;
            local_318 = ((float)(((float10)iVar22 + extraout_ST1_11) - extraout_ST0_17) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_310 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            local_6e8 = (float)iVar21;
            iVar26 = FUN_004d4db0(local_6e8);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_18,local_6e4,
                         (float)iVar26);
            iVar26 = FUN_004d4db0();
            fVar34 = (float10)local_6cc;
            fVar35 = ((float10)iVar26 + (float10)fVar4) - fVar34;
            fVar2 = (float)((float10)iVar23 + (float10)fVar4);
            local_194 = *(undefined4 *)(in_ECX + 0x46);
            local_174 = *(undefined4 *)(in_ECX + 0x36);
            local_190 = *(undefined4 *)(in_ECX + 0x4a);
            local_170 = *(undefined4 *)(in_ECX + 0x3a);
            iVar23 = FUN_004d4db0();
            local_328 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_31c = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_318 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_314 = _DAT_0062f554 +
                        (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_310 = ((float)(((float10)iVar23 + extraout_ST1_12) - fVar34) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = ((float)extraout_ST0_19 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4db0(local_6e8);
            FUN_00402210(extraout_ECX_01,uVar16 & 0x100,uVar16 & 0x10,0,local_6e4,
                         (float)(iVar20 - iVar23));
          }
          else {
            local_328 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_324 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_320 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_31c = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_318 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_314 = _DAT_0062f554 +
                        ((fVar31 + fVar3) - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0;
            local_310 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_30c = ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(extraout_ECX_00,uVar16 & 0x100,uVar16 & 0x10,(float)local_6cc,local_6e4,
                         (float)iVar20,(float)iVar21);
          }
        }
      }
    }
    iVar27 = *(int *)(in_ECX + 0x224);
    iVar23 = *(int *)(iVar27 + 0x24);
    fVar2 = (float)iVar23;
    iVar29 = *(int *)(in_ECX + 0x28);
    pfVar33 = (float *)(iVar29 + 0x1c0);
    iVar26 = *(int *)(iVar27 + 0x28);
    fVar31 = (float)iVar26;
    fVar4 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + (float)*(int *)(in_ECX + 0x228);
    fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + (float)*(int *)(in_ECX + 0x22c);
    if (iVar27 != 0) {
      puVar28 = (undefined4 *)(in_ECX + 0x32);
      if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
        fVar4 = fVar4 + 0.0;
        fVar3 = fVar3 + 0.0;
        local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
        local_2c4 = _DAT_0062f554 +
                    _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
        local_2c0 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2bc = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_2b8 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2b4 = _DAT_0062f554 +
                    ((fVar3 + fVar31) - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
        local_2b0 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2ac = ((fVar3 + fVar31) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0
                    + _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        FUN_004019d0(iVar27,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
      }
      else {
        fVar4 = fVar4 + 0.0;
        local_6e4 = FUN_004d4db0();
        fVar3 = fVar3 + 0.0;
        local_6e4 = (int)ROUND(fVar4) % local_6e4;
        local_6cc = FUN_004d4da0();
        local_6cc = (int)ROUND(fVar3) % local_6cc;
        if (local_6e4 < 0) {
          iVar20 = FUN_004d4db0();
          local_6e4 = local_6e4 + iVar20;
        }
        if (local_6cc < 0) {
          iVar20 = FUN_004d4da0();
          local_6cc = local_6cc + iVar20;
        }
        iVar20 = local_6e4 + (int)ROUND(fVar2);
        iVar21 = local_6cc + (int)ROUND(fVar31);
        iVar22 = FUN_004d4da0();
        if (iVar22 < iVar21) {
          iVar23 = FUN_004d4db0();
          if (iVar23 < iVar20) {
            FUN_00401000(4);
            FUN_00401000(4);
            fVar5 = (float)local_6e4;
            iVar23 = FUN_004d4db0();
            fVar32 = ((float)iVar23 - fVar5) / fVar2;
            fVar6 = (float)local_6cc;
            iVar23 = FUN_004d4da0();
            fVar31 = ((float)iVar23 - fVar6) / fVar31;
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            FUN_00406030(fVar32);
            FUN_00406030(fVar31);
            local_438 = *(undefined4 **)(in_ECX + 0x42);
            local_3d8 = (float)*puVar28;
            iVar23 = FUN_004d4db0();
            local_434 = local_624;
            iVar22 = FUN_004d4db0();
            iVar24 = FUN_004d4da0();
            fVar34 = (float10)fVar3;
            fVar35 = (float10)iVar24 + fVar34;
            local_3d0 = fVar32;
            iVar24 = FUN_004d4da0();
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = ((((float)iVar23 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_2bc = ((float)extraout_ST0_20 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0 + _DAT_0062f554;
            local_2b8 = ((float)(((float10)iVar22 + extraout_ST1_13) - extraout_ST0_21) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        _DAT_00628ab0 +
                        ((float)(fVar35 - (float10)local_6cc) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2b0 = ((float)extraout_ST1_14 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_2ac = ((float)(((float10)iVar24 + fVar34) - extraout_ST0_22) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)iVar23);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_23,local_6cc,
                         (float)iVar23);
            iVar23 = FUN_004d4db0();
            local_438 = local_624;
            fVar2 = fVar2 + fVar4;
            local_434 = *(undefined4 **)(in_ECX + 0x46);
            local_3d4 = *(float *)(in_ECX + 0x36);
            iVar22 = FUN_004d4da0();
            local_430 = local_6e8;
            fVar34 = extraout_ST0_24;
            fVar35 = extraout_ST1_15;
            iVar24 = FUN_004d4db0();
            iVar25 = FUN_004d4da0();
            local_2c8 = _DAT_0062f550 +
                        _DAT_00628aac +
                        ((((float)iVar23 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2bc = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_2b8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        ((((float)iVar22 + fVar3) - fVar6) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_2b0 = ((float)(((float10)iVar24 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_2ac = ((float)((extraout_ST0_25 + (float10)iVar25) - extraout_ST1_16) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            local_3cc = fVar32;
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)iVar23);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,(float)(iVar20 - iVar23));
            iVar23 = FUN_004d4da0();
            fVar34 = extraout_ST0_26;
            iVar22 = FUN_004d4db0();
            fVar35 = extraout_ST0_27;
            fVar37 = extraout_ST1_17;
            iVar24 = FUN_004d4da0();
            fVar36 = extraout_ST0_28;
            local_3d4 = fVar32;
            iVar25 = FUN_004d4db0();
            fVar31 = (float)(extraout_ST1_18 + (float10)iVar26);
            local_42c = *(undefined4 *)(in_ECX + 0x4e);
            local_3cc = *(float *)(in_ECX + 0x3e);
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 +
                        ((((float)iVar23 + fVar3) - fVar6) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = ((((float)iVar22 + fVar4) - fVar5) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_2bc = ((float)(((float10)iVar24 + fVar35) - fVar37) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_2b8 = ((float)(((float10)iVar25 + fVar36) - extraout_ST0_29) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2b0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)(iVar21 - iVar23));
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_30,0,(float)iVar23)
            ;
            iVar23 = FUN_004d4db0();
            iVar26 = FUN_004d4da0();
            fVar35 = (float10)local_6cc;
            fVar36 = ((float10)iVar26 + (float10)fVar3) - fVar35;
            fVar34 = extraout_ST1_19;
            local_3d8 = fVar32;
            iVar26 = FUN_004d4da0();
            local_434 = (undefined4 *)local_6e8;
            local_430 = *(float *)(in_ECX + 0x4a);
            local_3d0 = *(float *)(in_ECX + 0x3a);
            iVar22 = FUN_004d4db0();
            local_2c8 = _DAT_0062f550 +
                        _DAT_00628aac +
                        ((((float)iVar23 + fVar4) - fVar5) - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4))
            ;
            local_2c0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2bc = ((float)(((float10)iVar26 + extraout_ST1_20) - fVar35) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_2b8 = ((float)extraout_ST0_31 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_2b0 = ((float)(((float10)iVar22 + extraout_ST1_21) - fVar34) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = ((float)extraout_ST0_32 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            iVar23 = FUN_004d4db0((float)(iVar21 - iVar23));
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar20 - iVar23));
          }
          else {
            FUN_00401000(4);
            FUN_00401000(4);
            iVar23 = FUN_004d4da0();
            fVar31 = ((float)iVar23 - (float)local_6cc) / fVar31;
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            FUN_00406030(fVar31);
            local_1d8 = *(undefined4 *)(in_ECX + 0x42);
            fVar2 = fVar2 + fVar4;
            local_1b8 = (undefined4 *)*puVar28;
            local_1d4 = *(float *)(in_ECX + 0x46);
            local_1b4 = *(undefined4 *)(in_ECX + 0x36);
            iVar22 = FUN_004d4da0();
            local_1d0 = local_6e8;
            iVar24 = FUN_004d4da0();
            local_1ac = local_624;
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2bc = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_2b8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        ((((float)iVar22 + fVar3) - (float)local_6cc) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_2b0 = ((float)extraout_ST0_33 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_2ac = ((float)(((float10)iVar24 + extraout_ST1_22) - extraout_ST0_34) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            local_1cc = iVar23;
            iVar22 = FUN_004d4da0();
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                         (float)iVar20,(float)iVar22);
            iVar27 = FUN_004d4da0();
            local_1b8 = local_624;
            fVar35 = (float10)local_6cc;
            fVar36 = ((float10)iVar27 + (float10)fVar3) - fVar35;
            fVar34 = extraout_ST0_35;
            local_1d8 = iVar23;
            iVar23 = FUN_004d4da0();
            local_1d4 = local_6e8;
            local_1d0 = *(float *)(in_ECX + 0x4a);
            local_1b0 = *(undefined4 *)(in_ECX + 0x3a);
            local_1cc = *(undefined4 *)(in_ECX + 0x4e);
            local_1ac = *(undefined4 **)(in_ECX + 0x3e);
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4))
            ;
            local_2c0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2bc = ((float)(((float10)iVar23 + extraout_ST1_23) - fVar35) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
            local_2b8 = ((float)extraout_ST0_36 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                        _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        ((float)(extraout_ST1_23 + (float10)iVar26) -
                        _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_2b0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = ((float)(extraout_ST1_23 + (float10)iVar26) -
                        *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4da0();
            FUN_00402210(extraout_ECX_02,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,
                         (float)iVar20,(float)(iVar21 - iVar23));
          }
        }
        else {
          iVar26 = FUN_004d4db0();
          if (iVar26 < iVar20) {
            FUN_00401000(4);
            FUN_00401000(4);
            iVar26 = FUN_004d4db0();
            fVar2 = ((float)iVar26 - (float)local_6e4) / fVar2;
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            FUN_00406030(fVar2);
            local_218 = *(float *)(in_ECX + 0x42);
            local_1f8 = *puVar28;
            iVar22 = FUN_004d4db0();
            local_214 = local_6e8;
            fVar34 = extraout_ST1_24;
            local_1f4 = iVar26;
            iVar24 = FUN_004d4db0();
            local_210 = local_624;
            fVar31 = fVar31 + fVar3;
            local_20c = *(undefined4 **)(in_ECX + 0x4e);
            local_1ec = *(undefined4 *)(in_ECX + 0x3e);
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = ((((float)iVar22 + fVar4) - (float)local_6e4) - *pfVar33 * _DAT_0062f548) +
                        _DAT_00628aac + _DAT_0062f550;
            local_2bc = ((float)extraout_ST0_37 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0 + _DAT_0062f554;
            local_2b8 = ((float)(((float10)iVar24 + extraout_ST1_25) - extraout_ST0_38) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2b0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                        _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar22 = FUN_004d4db0((float)iVar21);
            FUN_00402210(iVar27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_39,local_6cc,
                         (float)iVar22);
            iVar27 = FUN_004d4db0();
            local_218 = local_6e8;
            fVar34 = (float10)local_6e4;
            fVar35 = ((float10)iVar27 + (float10)fVar4) - fVar34;
            fVar2 = (float)((float10)iVar23 + (float10)fVar4);
            local_214 = *(float *)(in_ECX + 0x46);
            local_1f4 = *(undefined4 *)(in_ECX + 0x36);
            local_210 = *(undefined4 **)(in_ECX + 0x4a);
            local_1f0 = *(undefined4 *)(in_ECX + 0x3a);
            local_1f8 = iVar26;
            iVar23 = FUN_004d4db0();
            local_20c = local_624;
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2bc = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_2b8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2b4 = _DAT_0062f554 +
                        (fVar31 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0;
            local_2b0 = ((float)(((float10)iVar23 + extraout_ST1_26) - fVar34) -
                        *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = ((float)extraout_ST0_40 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            iVar23 = FUN_004d4db0((float)iVar21);
            FUN_00402210(extraout_ECX_04,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                         (float)(iVar20 - iVar23));
          }
          else {
            local_2c8 = _DAT_0062f550 + _DAT_00628aac + (fVar4 - _DAT_0062f548 * *pfVar33);
            local_2c4 = _DAT_0062f554 +
                        _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
            local_2c0 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_2bc = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                        _DAT_0062f554;
            local_2b8 = ((fVar2 + fVar4) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
            ;
            local_2b4 = _DAT_0062f554 +
                        ((fVar31 + fVar3) - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) +
                        _DAT_00628ab0;
            local_2b0 = (fVar4 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
            local_2ac = ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                        _DAT_00628ab0 + _DAT_0062f554;
            uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
            FUN_00402210(extraout_ECX_03,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                         (float)iVar20,(float)iVar21);
          }
        }
      }
    }
    FUN_00431710(*(undefined4 *)(in_ECX + 0x278));
    FUN_004707e0();
    return;
  }
  iVar23 = *(int *)(in_ECX + 0x28);
  iVar26 = *(int *)(*(int *)(in_ECX + 0x2c) + 8);
  pfVar33 = (float *)(iVar23 + 0x1c0);
  if (iVar26 != 0) {
    fVar2 = *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14);
    puVar28 = (undefined4 *)(in_ECX + 0x32);
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
      local_268 = _DAT_0062f550 + _DAT_00628aac + (fVar2 - _DAT_0062f548 * *pfVar33);
      local_264 = _DAT_0062f554 +
                  _DAT_00628ab0 +
                  ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18)) -
                  _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
      local_260 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
                   ) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_25c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18)) -
                  _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
      local_258 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0x1c)
                   ) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_254 = _DAT_0062f554 +
                  ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                   *(float *)(in_ECX + 0x20)) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                  _DAT_00628ab0;
      local_250 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) - *pfVar33 * _DAT_0062f548
                  ) + _DAT_00628aac + _DAT_0062f550;
      local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                   *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                  _DAT_00628ab0 + _DAT_0062f554;
      uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_004019d0(iVar26,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
    }
    else {
      local_6e4 = FUN_004d4db0();
      fVar31 = *(float *)(in_ECX + 0x10);
      fVar4 = *(float *)(in_ECX + 0x18);
      local_6e4 = (int)ROUND(fVar2) % local_6e4;
      local_6dc = FUN_004d4da0();
      local_6dc = (int)ROUND(fVar31 + fVar4) % local_6dc;
      if (local_6e4 < 0) {
        iVar27 = FUN_004d4db0();
        local_6e4 = local_6e4 + iVar27;
      }
      if (local_6dc < 0) {
        iVar27 = FUN_004d4da0();
        local_6dc = local_6dc + iVar27;
      }
      iVar29 = local_6e4 + (int)ROUND(*(float *)(in_ECX + 0x1c));
      iVar27 = local_6dc + (int)ROUND(*(float *)(in_ECX + 0x20));
      iVar20 = FUN_004d4da0();
      if (iVar20 < iVar27) {
        iVar20 = FUN_004d4db0();
        if (iVar20 < iVar29) {
          fVar17 = (float)local_6e4;
          iVar20 = FUN_004d4db0();
          fVar18 = ((float)iVar20 - fVar17) / *(float *)(in_ECX + 0x1c);
          fVar19 = (float)local_6dc;
          iVar20 = FUN_004d4da0();
          fVar2 = ((float)iVar20 - fVar19) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar2);
          FUN_00406030(fVar18);
          FUN_00406030(fVar2);
          FUN_00406030(fVar18);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar18);
          FUN_00406030(fVar2);
          FUN_00406030(fVar18);
          FUN_00406030(fVar2);
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          local_3a8 = *(undefined4 *)(in_ECX + 0x42);
          local_358 = (float)*puVar28;
          iVar21 = FUN_004d4db0();
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x10);
          fVar7 = *(float *)(in_ECX + 0x18);
          iVar22 = FUN_004d4db0();
          fVar8 = *(float *)(in_ECX + 0xc);
          fVar9 = *(float *)(in_ECX + 0x14);
          iVar24 = FUN_004d4da0();
          fVar10 = *(float *)(in_ECX + 0x10);
          fVar11 = *(float *)(in_ECX + 0x18);
          fVar12 = *(float *)(in_ECX + 0xc);
          fVar13 = *(float *)(in_ECX + 0x14);
          local_350 = fVar18;
          iVar25 = FUN_004d4da0();
          local_268 = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar31) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((fVar4 + fVar3) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4))
          ;
          local_260 = (((fVar5 + fVar32 + (float)iVar21) - fVar17) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_25c = ((fVar6 + fVar7) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0
                      + _DAT_0062f554;
          local_258 = ((float)(((float10)fVar8 + (float10)fVar9 + (float10)iVar22) - extraout_ST0_83
                              ) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      (((fVar10 + fVar11 + (float)iVar24) - fVar19) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_250 = ((fVar12 + fVar13) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
          ;
          local_24c = ((float)(((float10)*(float *)(in_ECX + 0x10) +
                                (float10)*(float *)(in_ECX + 0x18) + (float10)iVar25) -
                              extraout_ST0_84) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_39c = iVar20;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(extraout_ECX_11,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_85,local_6dc
                       ,(float)iVar21);
          iVar21 = FUN_004d4db0();
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x1c);
          fVar7 = *(float *)(in_ECX + 0x10);
          fVar8 = *(float *)(in_ECX + 0x18);
          local_3a4 = *(undefined4 *)(in_ECX + 0x46);
          local_354 = *(float *)(in_ECX + 0x36);
          fVar9 = *(float *)(in_ECX + 0xc);
          fVar10 = *(float *)(in_ECX + 0x14);
          fVar11 = *(float *)(in_ECX + 0x1c);
          iVar22 = FUN_004d4da0();
          fVar12 = *(float *)(in_ECX + 0x10);
          fVar13 = *(float *)(in_ECX + 0x18);
          iVar24 = FUN_004d4db0();
          fVar14 = *(float *)(in_ECX + 0xc);
          fVar15 = *(float *)(in_ECX + 0x14);
          iVar25 = FUN_004d4da0();
          local_268 = _DAT_0062f550 +
                      _DAT_00628aac +
                      (((fVar2 + fVar31 + (float)iVar21) - fVar17) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((fVar4 + fVar3) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4))
          ;
          local_260 = ((fVar5 + fVar32 + fVar6) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((fVar7 + fVar8) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0
                      + _DAT_0062f554;
          local_258 = ((fVar9 + fVar10 + fVar11) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      (((fVar12 + fVar13 + (float)iVar22) - fVar19) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0;
          local_250 = ((float)(((float10)fVar14 + (float10)fVar15 + (float10)iVar24) -
                              extraout_ST1_55) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_24c = ((float)(((float10)*(float *)(in_ECX + 0x10) +
                                (float10)*(float *)(in_ECX + 0x18) + (float10)iVar25) -
                              extraout_ST0_86) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_34c = fVar18;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(iVar26,uVar16 & 0x100,uVar16 & 0x10,0,local_6dc,(float)(iVar29 - iVar21));
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          local_6e8 = (float)FUN_004d4da0();
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          local_3a8 = iVar20;
          iVar20 = FUN_004d4db0();
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          iVar21 = FUN_004d4da0();
          fVar6 = *(float *)(in_ECX + 0x10);
          fVar7 = *(float *)(in_ECX + 0x18);
          local_354 = fVar18;
          iVar22 = FUN_004d4db0();
          local_39c = *(undefined4 *)(in_ECX + 0x4e);
          local_34c = *(float *)(in_ECX + 0x3e);
          local_268 = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar31) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      (((fVar4 + fVar3 + (float)(int)local_6e8) - fVar19) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_260 = (((fVar5 + fVar32 + (float)iVar20) - fVar17) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_25c = ((float)(((float10)fVar6 + (float10)fVar7 + (float10)iVar21) - extraout_ST1_56
                              ) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_258 = ((float)(((float10)*(float *)(in_ECX + 0xc) +
                                (float10)*(float *)(in_ECX + 0x14) + (float10)iVar22) -
                              extraout_ST0_87) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_250 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar20 = FUN_004d4da0();
          iVar20 = FUN_004d4db0((float)(iVar27 - iVar20));
          FUN_00402210(iVar26,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_88,0,(float)iVar20);
          iVar20 = FUN_004d4db0();
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          iVar21 = FUN_004d4da0();
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x1c);
          local_358 = fVar18;
          iVar22 = FUN_004d4da0();
          fVar7 = *(float *)(in_ECX + 0x10);
          fVar8 = *(float *)(in_ECX + 0x18);
          fVar9 = *(float *)(in_ECX + 0xc);
          fVar10 = *(float *)(in_ECX + 0x14);
          fVar11 = *(float *)(in_ECX + 0x1c);
          fVar12 = *(float *)(in_ECX + 0x10);
          fVar13 = *(float *)(in_ECX + 0x18);
          fVar14 = *(float *)(in_ECX + 0x20);
          local_3a0 = *(undefined4 *)(in_ECX + 0x4a);
          local_350 = *(float *)(in_ECX + 0x3a);
          iVar24 = FUN_004d4db0();
          local_268 = _DAT_0062f550 +
                      _DAT_00628aac +
                      (((fVar2 + fVar31 + (float)iVar20) - fVar17) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      (((fVar4 + fVar3 + (float)iVar21) - fVar19) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_260 = ((fVar5 + fVar32 + fVar6) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((float)(((float10)fVar7 + (float10)fVar8 + (float10)iVar22) - extraout_ST0_89
                              ) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_258 = ((fVar9 + fVar10 + fVar11) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      ((fVar12 + fVar13 + fVar14) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                      _DAT_00628ab0;
          local_250 = ((float)(((float10)*(float *)(in_ECX + 0xc) +
                                (float10)*(float *)(in_ECX + 0x14) + (float10)iVar24) -
                              extraout_ST0_90) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          iVar23 = FUN_004d4db0((float)(iVar27 - iVar23));
          FUN_00402210(iVar26,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar29 - iVar23));
        }
        else {
          fVar17 = (float)local_6dc;
          iVar26 = FUN_004d4da0();
          fVar2 = ((float)iVar26 - fVar17) / *(float *)(in_ECX + 0x20);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          local_58 = *(undefined4 *)(in_ECX + 0x42);
          local_138 = *puVar28;
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x1c);
          fVar7 = *(float *)(in_ECX + 0x10);
          fVar8 = *(float *)(in_ECX + 0x18);
          local_54 = *(undefined4 *)(in_ECX + 0x46);
          local_134 = *(undefined4 *)(in_ECX + 0x36);
          fVar9 = *(float *)(in_ECX + 0xc);
          fVar10 = *(float *)(in_ECX + 0x14);
          fVar11 = *(float *)(in_ECX + 0x1c);
          iVar20 = FUN_004d4da0();
          fVar12 = *(float *)(in_ECX + 0x10);
          fVar13 = *(float *)(in_ECX + 0x18);
          fVar14 = *(float *)(in_ECX + 0xc);
          fVar15 = *(float *)(in_ECX + 0x14);
          iVar21 = FUN_004d4da0();
          local_268 = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar31) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((fVar4 + fVar3) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4))
          ;
          local_260 = ((fVar5 + fVar32 + fVar6) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((fVar7 + fVar8) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0
                      + _DAT_0062f554;
          local_258 = ((fVar9 + fVar10 + fVar11) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      (((fVar12 + fVar13 + (float)iVar20) - fVar17) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0;
          local_250 = ((fVar14 + fVar15) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550
          ;
          local_24c = ((float)(((float10)*(float *)(in_ECX + 0x10) +
                                (float10)*(float *)(in_ECX + 0x18) + (float10)iVar21) -
                              extraout_ST0_91) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_6d8 = (float)iVar29;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_4c = iVar26;
          iVar29 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_12,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6dc,
                       local_6d8,(float)iVar29);
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          local_6e8 = (float)FUN_004d4da0();
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x1c);
          local_58 = iVar26;
          iVar26 = FUN_004d4da0();
          local_50 = *(undefined4 *)(in_ECX + 0x4a);
          local_130 = *(undefined4 *)(in_ECX + 0x3a);
          local_4c = *(undefined4 *)(in_ECX + 0x4e);
          local_12c = *(undefined4 *)(in_ECX + 0x3e);
          local_268 = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar31) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      (((fVar4 + fVar3 + (float)(int)local_6e8) - fVar17) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_260 = ((fVar5 + fVar32 + fVar6) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((float)(((float10)*(float *)(in_ECX + 0x10) +
                                (float10)*(float *)(in_ECX + 0x18) + (float10)iVar26) -
                              extraout_ST0_92) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_258 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                       *(float *)(in_ECX + 0x1c)) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                      _DAT_00628ab0;
          local_250 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_13,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,local_6d8,
                       (float)(iVar27 - iVar23));
        }
      }
      else {
        iVar26 = FUN_004d4db0();
        if (iVar26 < iVar29) {
          fVar15 = (float)local_6e4;
          iVar26 = FUN_004d4db0();
          fVar2 = ((float)iVar26 - fVar15) / *(float *)(in_ECX + 0x1c);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          local_88 = *(undefined4 *)(in_ECX + 0x42);
          local_c8 = *puVar28;
          iVar20 = FUN_004d4db0();
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x10);
          fVar7 = *(float *)(in_ECX + 0x18);
          local_c4 = iVar26;
          iVar21 = FUN_004d4db0();
          local_7c = *(undefined4 *)(in_ECX + 0x4e);
          local_bc = *(undefined4 *)(in_ECX + 0x3e);
          local_268 = _DAT_0062f550 + _DAT_00628aac + ((fVar2 + fVar31) - _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((fVar4 + fVar3) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4))
          ;
          local_260 = (((fVar5 + fVar32 + (float)iVar20) - fVar15) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_25c = ((fVar6 + fVar7) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0
                      + _DAT_0062f554;
          local_258 = ((float)(((float10)*(float *)(in_ECX + 0xc) +
                                (float10)*(float *)(in_ECX + 0x14) + (float10)iVar21) -
                              extraout_ST0_93) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_250 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_6d8 = (float)iVar27;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar27 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_15,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_94,local_6dc
                       ,(float)iVar27);
          local_6e8 = (float)FUN_004d4db0();
          fVar2 = *(float *)(in_ECX + 0xc);
          fVar31 = *(float *)(in_ECX + 0x14);
          fVar4 = *(float *)(in_ECX + 0x10);
          fVar3 = *(float *)(in_ECX + 0x18);
          fVar5 = *(float *)(in_ECX + 0xc);
          fVar32 = *(float *)(in_ECX + 0x14);
          fVar6 = *(float *)(in_ECX + 0x1c);
          fVar7 = *(float *)(in_ECX + 0x10);
          fVar8 = *(float *)(in_ECX + 0x18);
          local_84 = *(undefined4 *)(in_ECX + 0x46);
          local_c4 = *(undefined4 *)(in_ECX + 0x36);
          fVar9 = *(float *)(in_ECX + 0xc);
          fVar10 = *(float *)(in_ECX + 0x14);
          fVar11 = *(float *)(in_ECX + 0x1c);
          fVar12 = *(float *)(in_ECX + 0x10);
          fVar13 = *(float *)(in_ECX + 0x18);
          fVar14 = *(float *)(in_ECX + 0x20);
          local_80 = *(undefined4 *)(in_ECX + 0x4a);
          local_c0 = *(undefined4 *)(in_ECX + 0x3a);
          local_c8 = iVar26;
          iVar26 = FUN_004d4db0();
          local_268 = _DAT_0062f550 +
                      _DAT_00628aac +
                      (((fVar2 + fVar31 + (float)(int)local_6e8) - fVar15) -
                      _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((fVar4 + fVar3) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4))
          ;
          local_260 = ((fVar5 + fVar32 + fVar6) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((fVar7 + fVar8) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0
                      + _DAT_0062f554;
          local_258 = ((fVar9 + fVar10 + fVar11) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      ((fVar12 + fVar13 + fVar14) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                      _DAT_00628ab0;
          local_250 = ((float)(((float10)*(float *)(in_ECX + 0xc) +
                                (float10)*(float *)(in_ECX + 0x14) + (float10)iVar26) -
                              extraout_ST0_95) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_16,uVar16 & 0x100,uVar16 & 0x10,0,local_6dc,
                       (float)(iVar29 - iVar23));
        }
        else {
          local_268 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) -
                      _DAT_0062f548 * *pfVar33);
          local_264 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18)) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4));
          local_260 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                       *(float *)(in_ECX + 0x1c)) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_25c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18)) -
                      _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
          local_258 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14) +
                       *(float *)(in_ECX + 0x1c)) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_254 = _DAT_0062f554 +
                      ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - _DAT_0062f54c * *(float *)(iVar23 + 0x1c4)) +
                      _DAT_00628ab0;
          local_250 = ((*(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x14)) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_24c = ((*(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x18) +
                       *(float *)(in_ECX + 0x20)) - *(float *)(iVar23 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(extraout_ECX_14,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6dc,
                       (float)iVar29,(float)iVar27);
        }
      }
    }
  }
  iVar23 = *(int *)(in_ECX + 0x1f0);
  iVar26 = *(int *)(iVar23 + 0x24);
  iVar27 = *(int *)(iVar23 + 0x28);
  fVar2 = (float)iVar26;
  iVar29 = *(int *)(in_ECX + 0x28);
  fVar31 = (float)iVar27;
  pfVar33 = (float *)(iVar29 + 0x1c0);
  fVar4 = (float)-(iVar26 / 2);
  fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x20c);
  if (iVar23 != 0) {
    fVar5 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x208) +
            fVar4;
    puVar28 = (undefined4 *)(in_ECX + 0x32);
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
      fVar3 = fVar3 + (float)-(iVar27 / 2);
      local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
      local_2a4 = _DAT_0062f554 +
                  _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
      local_2a0 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_29c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_298 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_294 = _DAT_0062f554 +
                  ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
      local_290 = (fVar5 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_28c = _DAT_00628ab0 + ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                  _DAT_0062f554;
      uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_004019d0(iVar23,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
    }
    else {
      local_6e4 = FUN_004d4db0();
      fVar3 = fVar3 + (float)-(iVar27 / 2);
      local_6e4 = (int)ROUND(fVar5) % local_6e4;
      local_6cc = FUN_004d4da0();
      local_6cc = (int)ROUND(fVar3) % local_6cc;
      if (local_6e4 < 0) {
        iVar20 = FUN_004d4db0();
        local_6e4 = local_6e4 + iVar20;
      }
      if (local_6cc < 0) {
        iVar20 = FUN_004d4da0();
        local_6cc = local_6cc + iVar20;
      }
      iVar22 = local_6e4 + (int)ROUND(fVar2);
      iVar20 = local_6cc + (int)ROUND(fVar31);
      iVar21 = FUN_004d4da0();
      if (iVar21 < iVar20) {
        iVar26 = FUN_004d4db0();
        if (iVar26 < iVar22) {
          fVar32 = (float)local_6e4;
          iVar26 = FUN_004d4db0();
          fVar6 = ((float)iVar26 - fVar32) / fVar2;
          fVar7 = (float)local_6cc;
          iVar26 = FUN_004d4da0();
          fVar31 = ((float)iVar26 - fVar7) / fVar31;
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          local_368 = *(undefined4 *)(in_ECX + 0x42);
          local_378 = (float)*puVar28;
          iVar21 = FUN_004d4db0();
          iVar24 = FUN_004d4db0();
          iVar25 = FUN_004d4da0();
          fVar34 = (float10)fVar3;
          fVar35 = (float10)iVar25 + fVar34;
          local_370 = fVar6;
          iVar25 = FUN_004d4da0();
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2a0 = ((((float)iVar21 + fVar5) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_29c = ((float)extraout_ST0_96 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_298 = ((float)(((float10)iVar24 + extraout_ST1_57) - extraout_ST0_97) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((float)(fVar35 - (float10)local_6cc) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_290 = ((float)extraout_ST1_58 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_28c = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_98) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_36c = fVar4;
          local_35c = iVar26;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(extraout_ECX_17,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_99,local_6cc
                       ,(float)iVar21);
          iVar21 = FUN_004d4db0();
          fVar2 = fVar2 + fVar5;
          local_364 = *(undefined4 *)(in_ECX + 0x46);
          local_374 = *(float *)(in_ECX + 0x36);
          iVar24 = FUN_004d4da0();
          local_370 = local_6d8;
          fVar34 = extraout_ST0_x00100;
          fVar35 = extraout_ST1_59;
          iVar25 = FUN_004d4db0();
          iVar30 = FUN_004d4da0();
          local_2a8 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar21 + fVar5) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_298 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      ((((float)iVar24 + fVar3) - fVar7) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_290 = ((float)(((float10)iVar25 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((float)((extraout_ST0_x00101 + (float10)iVar30) - extraout_ST1_60) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_36c = fVar6;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,(float)(iVar22 - iVar21));
          local_6e8 = (float)FUN_004d4da0();
          fVar35 = extraout_ST0_x00102;
          local_378 = fVar4;
          local_368 = iVar26;
          iVar26 = FUN_004d4db0();
          fVar36 = extraout_ST0_x00103;
          fVar37 = extraout_ST1_61;
          iVar21 = FUN_004d4da0();
          fVar34 = extraout_ST0_x00104;
          local_374 = fVar6;
          iVar24 = FUN_004d4db0();
          fVar31 = (float)(extraout_ST1_62 + (float10)iVar27);
          local_35c = *(undefined4 *)(in_ECX + 0x4e);
          local_36c = *(float *)(in_ECX + 0x3e);
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = ((((float)(int)local_6e8 + fVar3) - fVar7) -
                      _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
          local_2a0 = ((((float)iVar26 + fVar5) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_29c = ((float)(((float10)iVar21 + fVar36) - fVar37) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_298 = ((float)(((float10)iVar24 + fVar34) - extraout_ST0_x00105) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_290 = ((float)fVar35 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_370 = (float)iVar27;
          iVar26 = FUN_004d4da0();
          iVar26 = FUN_004d4db0((float)(iVar20 - iVar26));
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00106,0,
                       (float)iVar26);
          iVar26 = FUN_004d4db0();
          iVar21 = FUN_004d4da0();
          fVar35 = (float10)local_6cc;
          fVar36 = ((float10)iVar21 + (float10)fVar3) - fVar35;
          fVar34 = extraout_ST1_63;
          local_378 = fVar6;
          iVar21 = FUN_004d4da0();
          local_374 = local_6d8;
          local_360 = *(undefined4 *)(in_ECX + 0x4a);
          local_370 = *(float *)(in_ECX + 0x3a);
          iVar24 = FUN_004d4db0();
          local_2a8 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar26 + fVar5) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = ((float)(((float10)iVar21 + extraout_ST1_64) - fVar35) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_298 = ((float)extraout_ST0_x00107 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_290 = ((float)(((float10)iVar24 + extraout_ST1_65) - fVar34) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((float)extraout_ST0_x00108 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_36c = (float)iVar27;
          iVar26 = FUN_004d4da0();
          iVar26 = FUN_004d4db0((float)(iVar20 - iVar26));
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar22 - iVar26));
        }
        else {
          iVar23 = FUN_004d4da0();
          fVar31 = ((float)iVar23 - (float)local_6cc) / fVar31;
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          local_68 = *(undefined4 *)(in_ECX + 0x42);
          fVar2 = fVar2 + fVar5;
          local_e8 = (float)*puVar28;
          local_64 = *(float *)(in_ECX + 0x46);
          local_e4 = *(undefined4 *)(in_ECX + 0x36);
          iVar26 = FUN_004d4da0();
          local_60 = local_6e8;
          iVar21 = FUN_004d4da0();
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_298 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      ((((float)iVar26 + fVar3) - (float)local_6cc) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_290 = ((float)extraout_ST0_x00109 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((float)(((float10)iVar21 + extraout_ST1_66) - extraout_ST0_x00110) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          local_6d8 = (float)iVar22;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_dc = fVar4;
          local_5c = iVar23;
          iVar26 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_18,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                       local_6d8,(float)iVar26);
          fVar31 = (float)FUN_004d4da0();
          fVar35 = (float10)local_6cc;
          fVar36 = ((float10)(int)fVar31 + (float10)fVar3) - fVar35;
          fVar34 = extraout_ST0_x00111;
          local_e8 = fVar4;
          local_68 = iVar23;
          iVar23 = FUN_004d4da0();
          local_64 = local_6e8;
          local_60 = *(float *)(in_ECX + 0x4a);
          local_e0 = *(undefined4 *)(in_ECX + 0x3a);
          local_5c = *(undefined4 *)(in_ECX + 0x4e);
          local_dc = *(float *)(in_ECX + 0x3e);
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = ((float)(((float10)iVar23 + extraout_ST1_67) - fVar35) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_298 = ((float)extraout_ST0_x00112 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      ((float)(extraout_ST1_67 + (float10)iVar27) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_290 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((float)(extraout_ST1_67 + (float10)iVar27) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_19,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,local_6d8,
                       (float)(iVar20 - iVar23));
          local_6e8 = fVar31;
        }
      }
      else {
        iVar23 = FUN_004d4db0();
        if (iVar23 < iVar22) {
          iVar23 = FUN_004d4db0();
          fVar2 = ((float)iVar23 - (float)local_6e4) / fVar2;
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          local_a8 = *(float *)(in_ECX + 0x42);
          local_108 = *puVar28;
          iVar27 = FUN_004d4db0();
          local_a4 = local_6e8;
          fVar34 = extraout_ST1_68;
          local_104 = iVar23;
          iVar21 = FUN_004d4db0();
          fVar31 = fVar31 + fVar3;
          local_9c = *(float *)(in_ECX + 0x4e);
          local_fc = *(undefined4 *)(in_ECX + 0x3e);
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2a0 = ((((float)iVar27 + fVar5) - (float)local_6e4) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_29c = ((float)extraout_ST0_x00113 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_298 = ((float)(((float10)iVar21 + extraout_ST1_69) - extraout_ST0_x00114) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_290 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_6d8 = (float)iVar20;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_a0 = fVar4;
          iVar27 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_21,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00115,
                       local_6cc,(float)iVar27);
          fVar32 = (float)FUN_004d4db0();
          local_a8 = local_6e8;
          fVar34 = (float10)local_6e4;
          fVar35 = ((float10)(int)fVar32 + (float10)fVar5) - fVar34;
          fVar2 = (float)((float10)iVar26 + (float10)fVar5);
          local_a4 = *(float *)(in_ECX + 0x46);
          local_104 = *(undefined4 *)(in_ECX + 0x36);
          local_a0 = *(float *)(in_ECX + 0x4a);
          local_100 = *(undefined4 *)(in_ECX + 0x3a);
          local_108 = iVar23;
          iVar23 = FUN_004d4db0();
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_298 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_290 = ((float)(((float10)iVar23 + extraout_ST1_70) - fVar34) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((float)extraout_ST0_x00116 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_9c = fVar4;
          iVar23 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_22,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                       (float)(iVar22 - iVar23));
          local_6e8 = fVar32;
        }
        else {
          local_2a8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2a4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2a0 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_29c = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_298 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_294 = _DAT_0062f554 +
                      ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0;
          local_290 = (fVar5 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_28c = _DAT_00628ab0 +
                      ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(extraout_ECX_20,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                       (float)iVar22,(float)iVar20);
        }
      }
    }
  }
  iVar23 = *(int *)(in_ECX + 0x1f0);
  iVar26 = *(int *)(iVar23 + 0x24);
  iVar27 = *(int *)(iVar23 + 0x28);
  fVar2 = (float)iVar26;
  iVar29 = *(int *)(in_ECX + 0x28);
  fVar31 = (float)iVar27;
  pfVar33 = (float *)(iVar29 + 0x1c0);
  fVar4 = (float)-(iVar26 / 2);
  fVar3 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x214);
  if (iVar23 != 0) {
    fVar5 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + *(float *)(in_ECX + 0x210) +
            fVar4;
    puVar28 = (undefined4 *)(in_ECX + 0x32);
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) == 0) {
      fVar3 = fVar3 + (float)-(iVar27 / 2);
      local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
      local_2e4 = _DAT_0062f554 +
                  _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
      local_2e0 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2dc = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_2d8 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2d4 = _DAT_0062f554 +
                  ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
      local_2d0 = (fVar5 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2cc = _DAT_00628ab0 + ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                  _DAT_0062f554;
      uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_004019d0(iVar23,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
    }
    else {
      local_6e4 = FUN_004d4db0();
      fVar3 = fVar3 + (float)-(iVar27 / 2);
      local_6e4 = (int)ROUND(fVar5) % local_6e4;
      local_6cc = FUN_004d4da0();
      local_6cc = (int)ROUND(fVar3) % local_6cc;
      if (local_6e4 < 0) {
        iVar20 = FUN_004d4db0();
        local_6e4 = local_6e4 + iVar20;
      }
      if (local_6cc < 0) {
        iVar20 = FUN_004d4da0();
        local_6cc = local_6cc + iVar20;
      }
      iVar22 = local_6e4 + (int)ROUND(fVar2);
      iVar20 = local_6cc + (int)ROUND(fVar31);
      iVar21 = FUN_004d4da0();
      if (iVar21 < iVar20) {
        iVar26 = FUN_004d4db0();
        if (iVar26 < iVar22) {
          fVar32 = (float)local_6e4;
          iVar26 = FUN_004d4db0();
          fVar6 = ((float)iVar26 - fVar32) / fVar2;
          fVar7 = (float)local_6cc;
          iVar26 = FUN_004d4da0();
          fVar31 = ((float)iVar26 - fVar7) / fVar31;
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          local_3b8 = *(undefined4 *)(in_ECX + 0x42);
          local_3c8 = (float)*puVar28;
          iVar21 = FUN_004d4db0();
          local_3b4 = iVar27;
          iVar24 = FUN_004d4db0();
          iVar25 = FUN_004d4da0();
          fVar34 = (float10)fVar3;
          fVar35 = (float10)iVar25 + fVar34;
          local_3c0 = fVar6;
          iVar25 = FUN_004d4da0();
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2e0 = ((((float)iVar21 + fVar5) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2dc = ((float)extraout_ST0_x00117 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_2d8 = ((float)(((float10)iVar24 + extraout_ST1_71) - extraout_ST0_x00118) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((float)(fVar35 - (float10)local_6cc) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_2d0 = ((float)extraout_ST1_72 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2cc = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_x00119) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_3bc = fVar4;
          local_3ac = iVar26;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(extraout_ECX_23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00120,
                       local_6cc,(float)iVar21);
          iVar21 = FUN_004d4db0();
          fVar2 = fVar2 + fVar5;
          local_3b4 = *(undefined4 *)(in_ECX + 0x46);
          local_3c4 = *(float *)(in_ECX + 0x36);
          local_3b8 = iVar27;
          iVar24 = FUN_004d4da0();
          local_3c0 = local_6d8;
          fVar34 = extraout_ST0_x00121;
          fVar35 = extraout_ST1_73;
          iVar25 = FUN_004d4db0();
          iVar30 = FUN_004d4da0();
          local_2e8 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar21 + fVar5) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2d8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      ((((float)iVar24 + fVar3) - fVar7) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2d0 = ((float)(((float10)iVar25 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((float)((extraout_ST0_x00122 + (float10)iVar30) - extraout_ST1_74) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_3bc = fVar6;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,(float)(iVar22 - iVar21));
          local_6e8 = (float)FUN_004d4da0();
          fVar35 = extraout_ST0_x00123;
          local_3c8 = fVar4;
          local_3b8 = iVar26;
          iVar26 = FUN_004d4db0();
          fVar36 = extraout_ST0_x00124;
          fVar37 = extraout_ST1_75;
          iVar21 = FUN_004d4da0();
          fVar34 = extraout_ST0_x00125;
          local_3c4 = fVar6;
          iVar24 = FUN_004d4db0();
          fVar31 = (float)(extraout_ST1_76 + (float10)iVar27);
          local_3ac = *(undefined4 *)(in_ECX + 0x4e);
          local_3bc = *(float *)(in_ECX + 0x3e);
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = ((((float)(int)local_6e8 + fVar3) - fVar7) -
                      _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
          local_2e0 = ((((float)iVar26 + fVar5) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2dc = ((float)(((float10)iVar21 + fVar36) - fVar37) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_2d8 = ((float)(((float10)iVar24 + fVar34) - extraout_ST0_x00126) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_2d0 = ((float)fVar35 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar26 = FUN_004d4da0();
          iVar26 = FUN_004d4db0((float)(iVar20 - iVar26));
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00127,0,
                       (float)iVar26);
          iVar26 = FUN_004d4db0();
          iVar21 = FUN_004d4da0();
          fVar35 = (float10)local_6cc;
          fVar36 = ((float10)iVar21 + (float10)fVar3) - fVar35;
          fVar34 = extraout_ST1_77;
          local_3c8 = fVar6;
          iVar21 = FUN_004d4da0();
          local_3c4 = local_6d8;
          local_3b0 = *(undefined4 *)(in_ECX + 0x4a);
          local_3c0 = *(float *)(in_ECX + 0x3a);
          iVar24 = FUN_004d4db0();
          local_2e8 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar26 + fVar5) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = ((float)(((float10)iVar21 + extraout_ST1_78) - fVar35) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_2d8 = ((float)extraout_ST0_x00128 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2d0 = ((float)(((float10)iVar24 + extraout_ST1_79) - fVar34) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((float)extraout_ST0_x00129 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar26 = FUN_004d4da0();
          iVar26 = FUN_004d4db0((float)(iVar20 - iVar26));
          FUN_00402210(iVar23,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar22 - iVar26));
        }
        else {
          iVar23 = FUN_004d4da0();
          fVar31 = ((float)iVar23 - (float)local_6cc) / fVar31;
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          local_128 = *(undefined4 *)(in_ECX + 0x42);
          fVar2 = fVar2 + fVar5;
          local_98 = (float)*puVar28;
          local_124 = *(float *)(in_ECX + 0x46);
          local_94 = *(undefined4 *)(in_ECX + 0x36);
          iVar26 = FUN_004d4da0();
          local_120 = local_6e8;
          iVar21 = FUN_004d4da0();
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2d8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      ((((float)iVar26 + fVar3) - (float)local_6cc) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2d0 = ((float)extraout_ST0_x00130 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((float)(((float10)iVar21 + extraout_ST1_80) - extraout_ST0_x00131) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          local_6d8 = (float)iVar22;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_11c = iVar23;
          local_8c = fVar4;
          iVar26 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_24,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                       local_6d8,(float)iVar26);
          fVar31 = (float)FUN_004d4da0();
          fVar35 = (float10)local_6cc;
          fVar36 = ((float10)(int)fVar31 + (float10)fVar3) - fVar35;
          fVar34 = extraout_ST0_x00132;
          local_128 = iVar23;
          local_98 = fVar4;
          iVar23 = FUN_004d4da0();
          local_124 = local_6e8;
          local_120 = *(float *)(in_ECX + 0x4a);
          local_90 = *(undefined4 *)(in_ECX + 0x3a);
          local_11c = *(undefined4 *)(in_ECX + 0x4e);
          local_8c = *(float *)(in_ECX + 0x3e);
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = ((float)(((float10)iVar23 + extraout_ST1_81) - fVar35) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_2d8 = ((float)extraout_ST0_x00133 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      ((float)(extraout_ST1_81 + (float10)iVar27) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2d0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((float)(extraout_ST1_81 + (float10)iVar27) -
                      *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          FUN_00402210(extraout_ECX_25,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,local_6d8,
                       (float)(iVar20 - iVar23));
          local_6e8 = fVar31;
        }
      }
      else {
        iVar23 = FUN_004d4db0();
        if (iVar23 < iVar22) {
          iVar23 = FUN_004d4db0();
          fVar2 = ((float)iVar23 - (float)local_6e4) / fVar2;
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          FUN_00406030(fVar2);
          local_78 = *(float *)(in_ECX + 0x42);
          local_148 = *puVar28;
          iVar21 = FUN_004d4db0();
          local_74 = local_6e8;
          fVar34 = extraout_ST1_82;
          local_144 = iVar23;
          iVar24 = FUN_004d4db0();
          fVar31 = fVar31 + fVar3;
          local_6c = *(float *)(in_ECX + 0x4e);
          local_13c = *(undefined4 *)(in_ECX + 0x3e);
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2e0 = ((((float)iVar21 + fVar5) - (float)local_6e4) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2dc = ((float)extraout_ST0_x00134 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_2d8 = ((float)(((float10)iVar24 + extraout_ST1_83) - extraout_ST0_x00135) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c);
          local_2d0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_6d8 = (float)iVar20;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_70 = fVar4;
          iVar20 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_27,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00136,
                       local_6cc,(float)iVar20);
          fVar32 = (float)FUN_004d4db0();
          local_78 = local_6e8;
          fVar34 = (float10)local_6e4;
          fVar35 = ((float10)(int)fVar32 + (float10)fVar5) - fVar34;
          fVar2 = (float)((float10)iVar26 + (float10)fVar5);
          local_74 = *(float *)(in_ECX + 0x46);
          local_144 = *(undefined4 *)(in_ECX + 0x36);
          local_70 = *(float *)(in_ECX + 0x4a);
          local_140 = *(undefined4 *)(in_ECX + 0x3a);
          local_148 = iVar23;
          iVar23 = FUN_004d4db0();
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2d8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      (fVar31 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2d0 = ((float)(((float10)iVar23 + extraout_ST1_84) - fVar34) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((float)extraout_ST0_x00137 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_6c = fVar4;
          iVar23 = FUN_004d4db0(local_6d8);
          FUN_00402210(extraout_ECX_28,uVar16 & 0x100,uVar16 & 0x10,0,local_6cc,
                       (float)(iVar22 - iVar23));
          local_6e8 = fVar32;
        }
        else {
          local_2e8 = _DAT_0062f550 + _DAT_00628aac + (fVar5 - _DAT_0062f548 * *pfVar33);
          local_2e4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar3 - _DAT_0062f54c * *(float *)(iVar29 + 0x1c4));
          local_2e0 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2dc = (fVar3 - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2d8 = ((fVar2 + fVar5) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2d4 = _DAT_0062f554 +
                      ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0;
          local_2d0 = (fVar5 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2cc = _DAT_00628ab0 +
                      ((fVar31 + fVar3) - *(float *)(iVar29 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          FUN_00402210(extraout_ECX_26,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_6cc,
                       (float)iVar22,(float)iVar20);
        }
      }
    }
  }
  iVar29 = *(int *)(in_ECX + 0x1e4);
  iVar23 = *(int *)(iVar29 + 0x24);
  fVar2 = (float)iVar23;
  iVar20 = *(int *)(in_ECX + 0x28);
  pfVar33 = (float *)(iVar20 + 0x1c0);
  iVar26 = *(int *)(iVar29 + 0x28);
  fVar31 = (float)iVar26;
  fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) + (float)*(int *)(in_ECX + 0x1e8);
  fVar5 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + (float)*(int *)(in_ECX + 0x1ec);
  if (iVar29 != 0) {
    puVar28 = (undefined4 *)(in_ECX + 0x42);
    puVar1 = (undefined4 *)(in_ECX + 0x32);
    if ((*(ushort *)(*(int *)(in_ECX + 0x2c) + 6) & 0x200) != 0) {
      fVar3 = fVar3 + 0.0;
      local_6e4 = FUN_004d4db0();
      fVar5 = fVar5 + 0.0;
      local_6e4 = (int)ROUND(fVar3) % local_6e4;
      local_61c = FUN_004d4da0();
      local_61c = (int)ROUND(fVar5) % local_61c;
      if (local_6e4 < 0) {
        iVar21 = FUN_004d4db0();
        local_6e4 = local_6e4 + iVar21;
      }
      if (local_61c < 0) {
        iVar21 = FUN_004d4da0();
        local_61c = local_61c + iVar21;
      }
      iVar22 = (int)ROUND(fVar2) + local_6e4;
      iVar24 = (int)ROUND(fVar31) + local_61c;
      iVar21 = FUN_004d4da0();
      if (iVar21 < iVar24) {
        iVar23 = FUN_004d4db0();
        if (iVar23 < iVar22) {
          fVar32 = (float)local_6e4;
          iVar23 = FUN_004d4db0();
          fVar6 = ((float)iVar23 - fVar32) / fVar2;
          fVar7 = (float)local_61c;
          iVar23 = FUN_004d4da0();
          fVar31 = ((float)iVar23 - fVar7) / fVar31;
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          FUN_00406030(fVar6);
          FUN_00406030(fVar31);
          local_388 = *puVar28;
          local_398 = (float)*puVar1;
          iVar21 = FUN_004d4db0();
          local_384 = iVar27;
          iVar25 = FUN_004d4db0();
          iVar30 = FUN_004d4da0();
          fVar34 = (float10)fVar5;
          fVar35 = (float10)iVar30 + fVar34;
          local_390 = fVar6;
          iVar30 = FUN_004d4da0();
          local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
          local_304 = (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4)) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_300 = ((((float)iVar21 + fVar3) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2fc = ((float)extraout_ST0_x00138 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_00628ab0 + _DAT_0062f554;
          local_2f8 = ((float)(((float10)iVar25 + extraout_ST1_85) - extraout_ST0_x00139) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2f4 = _DAT_0062f554 +
                      _DAT_00628ab0 +
                      ((float)(fVar35 - (float10)local_61c) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c);
          local_2f0 = ((float)extraout_ST1_86 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2ec = ((float)(((float10)iVar30 + fVar34) - extraout_ST0_x00140) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_38c = fVar4;
          local_37c = iVar23;
          iVar21 = FUN_004d4da0();
          iVar21 = FUN_004d4db0((float)iVar21);
          FUN_00402210(extraout_ECX_29,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00141,
                       local_61c,(float)iVar21);
          iVar21 = FUN_004d4db0();
          fVar2 = fVar2 + fVar3;
          local_384 = *(undefined4 *)(in_ECX + 0x46);
          local_394 = *(float *)(in_ECX + 0x36);
          local_388 = iVar27;
          iVar27 = FUN_004d4da0();
          local_390 = local_6d8;
          fVar34 = extraout_ST0_x00142;
          fVar35 = extraout_ST1_87;
          iVar25 = FUN_004d4db0();
          iVar30 = FUN_004d4da0();
          local_308 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar21 + fVar3) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_304 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
          local_300 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2fc = (fVar5 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          local_2f8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2f4 = _DAT_0062f554 +
                      ((((float)iVar27 + fVar5) - fVar7) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2f0 = ((float)(((float10)iVar25 + fVar34) - fVar35) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2ec = _DAT_00628ab0 +
                      ((float)((extraout_ST0_x00143 + (float10)iVar30) - extraout_ST1_88) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          local_38c = fVar6;
          iVar27 = FUN_004d4da0();
          iVar27 = FUN_004d4db0((float)iVar27);
          FUN_00402210(iVar29,uVar16 & 0x100,uVar16 & 0x10,0,local_61c,(float)(iVar22 - iVar27));
          iVar27 = FUN_004d4da0();
          fVar36 = extraout_ST0_x00144;
          local_398 = fVar4;
          local_388 = iVar23;
          iVar23 = FUN_004d4db0();
          fVar35 = extraout_ST0_x00145;
          fVar37 = extraout_ST1_89;
          iVar21 = FUN_004d4da0();
          fVar34 = extraout_ST0_x00146;
          local_394 = fVar6;
          iVar25 = FUN_004d4db0();
          local_390 = local_6e8;
          fVar31 = (float)(extraout_ST1_90 + (float10)iVar26);
          local_37c = *(undefined4 *)(in_ECX + 0x4e);
          local_38c = *(float *)(in_ECX + 0x3e);
          local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
          local_304 = ((((float)iVar27 + fVar5) - fVar7) -
                      _DAT_0062f54c * *(float *)(iVar20 + 0x1c4)) + _DAT_00628ab0 + _DAT_0062f554;
          local_300 = ((((float)iVar23 + fVar3) - fVar32) - *pfVar33 * _DAT_0062f548) +
                      _DAT_00628aac + _DAT_0062f550;
          local_2fc = ((float)(((float10)iVar21 + fVar35) - fVar37) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_2f8 = ((float)(((float10)iVar25 + fVar34) - extraout_ST0_x00147) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2f4 = _DAT_0062f554 +
                      _DAT_00628ab0 + (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c);
          local_2f0 = ((float)fVar36 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2ec = (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          iVar23 = FUN_004d4db0((float)(iVar24 - iVar23));
          FUN_00402210(iVar29,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00148,0,
                       (float)iVar23);
          iVar23 = FUN_004d4db0();
          iVar26 = FUN_004d4da0();
          fVar35 = (float10)local_61c;
          fVar36 = ((float10)iVar26 + (float10)fVar5) - fVar35;
          fVar34 = extraout_ST1_91;
          local_398 = fVar6;
          iVar26 = FUN_004d4da0();
          local_394 = local_6d8;
          local_380 = *(undefined4 *)(in_ECX + 0x4a);
          local_390 = *(float *)(in_ECX + 0x3a);
          iVar27 = FUN_004d4db0();
          local_38c = local_6e8;
          local_308 = _DAT_0062f550 +
                      _DAT_00628aac +
                      ((((float)iVar23 + fVar3) - fVar32) - _DAT_0062f548 * *pfVar33);
          local_304 = _DAT_0062f554 +
                      _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
          local_300 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2fc = ((float)(((float10)iVar26 + extraout_ST1_92) - fVar35) -
                      *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
          local_2f8 = ((float)extraout_ST0_x00149 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                      _DAT_0062f550;
          local_2f4 = _DAT_0062f554 +
                      (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
          local_2f0 = ((float)(((float10)iVar27 + extraout_ST1_93) - fVar34) -
                      *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
          local_2ec = _DAT_00628ab0 +
                      ((float)extraout_ST0_x00150 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                      _DAT_0062f554;
          uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
          iVar23 = FUN_004d4da0();
          iVar23 = FUN_004d4db0((float)(iVar24 - iVar23));
          FUN_00402210(iVar29,uVar16 & 0x100,uVar16 & 0x10,0,0,(float)(iVar22 - iVar23));
          return;
        }
        iVar23 = FUN_004d4da0();
        fVar31 = ((float)iVar23 - (float)local_61c) / fVar31;
        FUN_00406030(fVar31);
        FUN_00406030(fVar31);
        FUN_00406030(fVar31);
        FUN_00406030(fVar31);
        local_118 = *puVar28;
        fVar2 = fVar2 + fVar3;
        local_f8 = (float)*puVar1;
        local_114 = *(float *)(in_ECX + 0x46);
        local_f4 = *(undefined4 *)(in_ECX + 0x36);
        iVar27 = FUN_004d4da0();
        local_110 = local_6e8;
        iVar29 = FUN_004d4da0();
        local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
        local_304 = _DAT_0062f554 +
                    _DAT_00628ab0 + (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
        local_300 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2fc = (fVar5 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_2f8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2f4 = _DAT_0062f554 +
                    ((((float)iVar27 + fVar5) - (float)local_61c) -
                    *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
        local_2f0 = ((float)extraout_ST0_x00151 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                    _DAT_0062f550;
        local_2ec = _DAT_00628ab0 +
                    ((float)(((float10)iVar29 + extraout_ST1_94) - extraout_ST0_x00152) -
                    *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_10c = iVar23;
        local_ec = fVar4;
        iVar27 = FUN_004d4da0();
        FUN_00402210(extraout_ECX_30,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_61c,
                     (float)iVar22,(float)iVar27);
        iVar27 = FUN_004d4da0();
        fVar35 = (float10)local_61c;
        fVar36 = ((float10)iVar27 + (float10)fVar5) - fVar35;
        fVar34 = extraout_ST0_x00153;
        local_118 = iVar23;
        local_f8 = fVar4;
        iVar23 = FUN_004d4da0();
        local_114 = local_6e8;
        local_110 = *(float *)(in_ECX + 0x4a);
        local_f0 = *(undefined4 *)(in_ECX + 0x3a);
        local_10c = *(undefined4 *)(in_ECX + 0x4e);
        local_ec = *(float *)(in_ECX + 0x3e);
        local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
        local_304 = _DAT_0062f554 +
                    _DAT_00628ab0 + ((float)fVar36 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
        local_300 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2fc = ((float)(((float10)iVar23 + extraout_ST1_95) - fVar35) -
                    *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554;
        local_2f8 = ((float)extraout_ST0_x00154 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac +
                    _DAT_0062f550;
        local_2f4 = _DAT_0062f554 +
                    ((float)(extraout_ST1_95 + (float10)iVar26) -
                    *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
        local_2f0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2ec = _DAT_00628ab0 +
                    ((float)(extraout_ST1_95 + (float10)iVar26) -
                    *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        iVar23 = FUN_004d4da0();
        FUN_00402210(extraout_ECX_31,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,0,(float)iVar22,
                     (float)(iVar24 - iVar23));
        return;
      }
      iVar26 = FUN_004d4db0();
      if (iVar26 < iVar22) {
        iVar26 = FUN_004d4db0();
        fVar2 = ((float)iVar26 - (float)local_6e4) / fVar2;
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        FUN_00406030(fVar2);
        local_d8 = (float)*puVar28;
        local_b8 = *puVar1;
        iVar27 = FUN_004d4db0();
        local_d4 = local_6e8;
        fVar34 = extraout_ST1_96;
        local_b4 = iVar26;
        iVar29 = FUN_004d4db0();
        fVar31 = fVar31 + fVar5;
        local_cc = *(float *)(in_ECX + 0x4e);
        local_ac = *(undefined4 *)(in_ECX + 0x3e);
        local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
        local_304 = (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4)) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_300 = ((((float)iVar27 + fVar3) - (float)local_6e4) - *pfVar33 * _DAT_0062f548) +
                    _DAT_00628aac + _DAT_0062f550;
        local_2fc = ((float)extraout_ST0_x00155 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                    _DAT_00628ab0 + _DAT_0062f554;
        local_2f8 = ((float)(((float10)iVar29 + extraout_ST1_97) - extraout_ST0_x00156) -
                    *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2f4 = _DAT_0062f554 +
                    _DAT_00628ab0 + (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c);
        local_2f0 = ((float)fVar34 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2ec = (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_d0 = fVar4;
        iVar27 = FUN_004d4db0((float)iVar24);
        FUN_00402210(extraout_ECX_33,uVar16 & 0x100,uVar16 & 0x10,(float)extraout_ST0_x00157,
                     local_61c,(float)iVar27);
        iVar27 = FUN_004d4db0();
        local_d8 = local_6e8;
        fVar34 = (float10)local_6e4;
        fVar35 = ((float10)iVar27 + (float10)fVar3) - fVar34;
        fVar2 = (float)((float10)iVar23 + (float10)fVar3);
        local_d4 = *(float *)(in_ECX + 0x46);
        local_b4 = *(undefined4 *)(in_ECX + 0x36);
        local_d0 = *(float *)(in_ECX + 0x4a);
        local_b0 = *(undefined4 *)(in_ECX + 0x3a);
        local_b8 = iVar26;
        iVar23 = FUN_004d4db0();
        local_308 = _DAT_0062f550 + _DAT_00628aac + ((float)fVar35 - _DAT_0062f548 * *pfVar33);
        local_304 = _DAT_0062f554 +
                    _DAT_00628ab0 + (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
        local_300 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2fc = (fVar5 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                    _DAT_0062f554;
        local_2f8 = (fVar2 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2f4 = _DAT_0062f554 +
                    (fVar31 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
        local_2f0 = ((float)(((float10)iVar23 + extraout_ST1_98) - fVar34) -
                    *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
        local_2ec = _DAT_00628ab0 +
                    ((float)extraout_ST0_x00158 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                    _DAT_0062f554;
        uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        local_cc = fVar4;
        iVar23 = FUN_004d4db0((float)iVar24);
        FUN_00402210(extraout_ECX_34,uVar16 & 0x100,uVar16 & 0x10,0,local_61c,
                     (float)(iVar22 - iVar23));
        return;
      }
      local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
      local_304 = _DAT_0062f554 +
                  _DAT_00628ab0 + (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4));
      local_300 = ((fVar2 + fVar3) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2fc = (fVar5 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 +
                  _DAT_0062f554;
      local_2f8 = ((fVar2 + fVar3) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2f4 = _DAT_0062f554 +
                  ((fVar31 + fVar5) - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
      local_2f0 = (fVar3 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
      local_2ec = _DAT_00628ab0 + ((fVar31 + fVar5) - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                  _DAT_0062f554;
      uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      FUN_00402210(extraout_ECX_32,uVar16 & 0x100,uVar16 & 0x10,(float)local_6e4,local_61c,
                   (float)iVar22,(float)iVar24);
      return;
    }
    fVar3 = fVar3 + 0.0;
    fVar5 = fVar5 + 0.0;
    local_308 = _DAT_0062f550 + _DAT_00628aac + (fVar3 - _DAT_0062f548 * *pfVar33);
    local_304 = _DAT_0062f554 + _DAT_00628ab0 + (fVar5 - _DAT_0062f54c * *(float *)(iVar20 + 0x1c4))
    ;
    local_300 = ((fVar2 + fVar3) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_2fc = (fVar5 - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0 + _DAT_0062f554
    ;
    local_2f8 = ((fVar2 + fVar3) - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_2f4 = _DAT_0062f554 +
                ((fVar5 + fVar31) - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) + _DAT_00628ab0;
    local_2f0 = (fVar3 - *pfVar33 * _DAT_0062f548) + _DAT_00628aac + _DAT_0062f550;
    local_2ec = _DAT_00628ab0 + ((fVar5 + fVar31) - *(float *)(iVar20 + 0x1c4) * _DAT_0062f54c) +
                _DAT_0062f554;
    uVar16 = *(ushort *)(*(int *)(in_ECX + 0x2c) + 6);
    FUN_004019d0(iVar29,uVar16 & 0x80,uVar16 & 0x100,uVar16 & 0x10,0);
  }
  return;
}

