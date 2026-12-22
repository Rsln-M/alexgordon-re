// rea decompile_all
// name: FUN_0047ff60
// address: 0x47ff60
// body: available
// range: 0x47ff60-0x4806c8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0047ff60(int param_1)

{
  int iVar1;
  int in_ECX;
  int *unaff_ESI;
  undefined8 uVar2;
  undefined1 auStack_68 [20];
  undefined4 uStack_54;
  char *pcStack_50;
  char *pcStack_4c;
  char *pcStack_48;
  undefined4 uStack_40;
  int iStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  int iStack_30;
  int iStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_10;
  void *local_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_005eaeb5;
  local_c = ExceptionList;
  uStack_28 = DAT_006245e0 ^ (uint)(auStack_68 + 0x44);
  ExceptionList = &local_c;
  if ((-1 < in_ECX) && (iStack_2c = unaff_ESI[in_ECX + 399], iStack_2c != 0)) {
    iStack_30 = 0x47ffa4;
    (**(code **)(*(int *)unaff_ESI[200] + 0x10))();
    if ((undefined4 *)unaff_ESI[in_ECX + 399] != (undefined4 *)0x0) {
      iStack_2c = 1;
      iStack_30 = 0x47ffb7;
      (*(code *)**(undefined4 **)unaff_ESI[in_ECX + 399])();
    }
    unaff_ESI[in_ECX + 399] = 0;
  }
  if ((param_1 < 0) || (unaff_ESI[param_1 + 399] == 0)) {
    switch(param_1) {
    case 0:
      iStack_2c = 0xa8;
      iStack_30 = 0x47ffee;
      iVar1 = FUN_005c324a();
      uStack_4 = 0;
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else {
        pcStack_48 = "mnLoading";
        pcStack_4c = (undefined1 *)0x480016;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x48001d;
        iVar1 = FUN_004a4920();
      }
      uStack_4 = 0xffffffff;
      unaff_ESI[399] = iVar1;
      unaff_ESI[0x1a0] = iVar1;
      break;
    case 1:
      iStack_2c = 0xd0;
      iStack_30 = 0x4800a5;
      iVar1 = FUN_005c324a();
      uStack_4 = 1;
      if (iVar1 == 0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[400] = 0;
      }
      else {
        pcStack_48 = "mnSplash";
        pcStack_4c = (undefined1 *)0x4800cd;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x4800d4;
        iVar1 = FUN_00480fb0();
        uStack_4 = 0xffffffff;
        unaff_ESI[400] = iVar1;
      }
      break;
    case 2:
      iStack_2c = 0xd0;
      iStack_30 = 0x480106;
      iVar1 = FUN_005c324a();
      uStack_4 = 2;
      if (iVar1 == 0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x191] = 0;
      }
      else {
        pcStack_48 = "mnMainMenu";
        pcStack_4c = (undefined1 *)0x48012e;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x480133;
        iVar1 = FUN_004a5350();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x191] = iVar1;
      }
      break;
    case 3:
      iStack_2c = 0xb0;
      iStack_30 = 0x480165;
      iVar1 = FUN_005c324a();
      uStack_4 = 3;
      if (iVar1 == 0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x192] = 0;
      }
      else {
        iStack_2c = 0xe;
        iStack_30 = 3;
        pcStack_50 = "scene";
        uStack_54 = 0x480191;
        FUN_00403890();
        puStack_10 = auStack_68;
        uStack_4._0_1_ = 4;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,3);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x192] = iVar1;
      }
      break;
    case 4:
      iStack_2c = 0xb0;
      iStack_30 = 0x4801e4;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 5;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x193] = 0;
      }
      else {
        iStack_2c = 0xd;
        iStack_30 = 4;
        pcStack_50 = "diamond_red";
        uStack_54 = 0x480211;
        FUN_00403890();
        uStack_4._0_1_ = 6;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,5);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x193] = iVar1;
      }
      break;
    case 5:
      iStack_2c = 0xb0;
      iStack_30 = 0x480264;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 7;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x194] = 0;
      }
      else {
        iStack_2c = 0xd;
        iStack_30 = 5;
        pcStack_50 = "diamond_yellow";
        uStack_54 = 0x480291;
        FUN_00403890();
        uStack_4._0_1_ = 8;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,7);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x194] = iVar1;
      }
      break;
    case 6:
      iStack_2c = 0xb0;
      iStack_30 = 0x4802e4;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 9;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x195] = 0;
      }
      else {
        iStack_2c = 0xd;
        iStack_30 = 6;
        pcStack_50 = "diamond_green";
        uStack_54 = 0x480311;
        FUN_00403890();
        uStack_4._0_1_ = 10;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,9);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x195] = iVar1;
      }
      break;
    case 7:
      iStack_2c = 0xb0;
      iStack_30 = 0x480364;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0xb;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x196] = 0;
      }
      else {
        iStack_2c = 0xd;
        iStack_30 = 7;
        pcStack_50 = "diamond_blue";
        uStack_54 = 0x480391;
        FUN_00403890();
        uStack_4._0_1_ = 0xc;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,0xb);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x196] = iVar1;
      }
      break;
    case 8:
      iStack_2c = 0xb0;
      iStack_30 = 0x4803e4;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0xd;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x197] = 0;
      }
      else {
        iStack_2c = 0xd;
        iStack_30 = 8;
        pcStack_50 = "diamond_magenta";
        uStack_54 = 0x480410;
        FUN_00403890();
        uStack_4._0_1_ = 0xe;
        FUN_00403890("mnSlide");
        uStack_4 = CONCAT31(uStack_4._1_3_,0xd);
        iVar1 = FUN_004aaa70();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x197] = iVar1;
      }
      break;
    case 9:
      iStack_2c = 0xb0;
      iStack_30 = 0x480463;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0xf;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x198] = 0;
      }
      else {
        pcStack_48 = "mnFinal";
        pcStack_4c = (undefined1 *)0x48048b;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x480492;
        iVar1 = FUN_004aafd0();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x198] = iVar1;
      }
      break;
    case 10:
      iStack_2c = 0xa0;
      iStack_30 = 0x4805ec;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0x13;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x199] = 0;
      }
      else {
        pcStack_48 = "mnGameOver";
        pcStack_4c = (undefined1 *)0x480614;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x48061b;
        iVar1 = FUN_00480c60();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x199] = iVar1;
      }
      break;
    case 0xb:
      iStack_2c = 0xc0;
      iStack_30 = 0x48064d;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0x14;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19a] = 0;
      }
      else {
        pcStack_48 = "mnWin";
        pcStack_4c = (undefined1 *)0x480675;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x48067c;
        iVar1 = FUN_004ab4d0();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19a] = iVar1;
      }
      break;
    case 0xc:
      iStack_2c = 0x354;
      iStack_30 = 0x4804c4;
      uVar2 = FUN_005c324a();
      puStack_10 = (undefined1 *)uVar2;
      uStack_4 = 0x10;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19b] = 0;
      }
      else {
        iStack_2c = CONCAT31((int3)((ulonglong)uVar2 >> 0x28),in_ECX != 2);
        pcStack_4c = "mnShop";
        pcStack_50 = (char *)0x4804f3;
        FUN_00403890();
        pcStack_50 = (char *)0x4804f9;
        pcStack_4c = puStack_10;
        iVar1 = FUN_004a9170();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19b] = iVar1;
      }
      break;
    case 0xd:
      iStack_2c = 0x1638;
      iStack_30 = 0x48058c;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0x12;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19c] = 0;
      }
      else {
        pcStack_48 = "mnMapMenu";
        pcStack_4c = (char *)0x4805b4;
        FUN_00403890();
        pcStack_4c = (undefined1 *)0x4805ba;
        pcStack_48 = puStack_10;
        iVar1 = FUN_004a5db0();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19c] = iVar1;
      }
      break;
    case 0xe:
      iStack_2c = 0x10c;
      iStack_30 = 0x48052b;
      puStack_10 = (undefined1 *)FUN_005c324a();
      uStack_4 = 0x11;
      if (puStack_10 == (undefined1 *)0x0) {
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19d] = 0;
      }
      else {
        pcStack_48 = "mnLoadLevel";
        pcStack_4c = (undefined1 *)0x480553;
        FUN_00403890();
        pcStack_48 = (undefined1 *)0x48055a;
        iVar1 = FUN_004a4cd0();
        uStack_4 = 0xffffffff;
        unaff_ESI[0x19d] = iVar1;
      }
      break;
    case 0x10:
      iStack_2c = 0x4806a9;
      FUN_0047f2b0();
      iStack_2c = 0x4806b5;
      (**(code **)(*unaff_ESI + 0xa8))();
      ExceptionList = local_c;
      return;
    }
    iStack_2c = unaff_ESI[0x31];
    iStack_30 = unaff_ESI[0x30];
    uStack_34 = 0;
    uStack_38 = 0;
    iStack_3c = 0x48005e;
    (**(code **)(*(int *)unaff_ESI[param_1 + 399] + 0xa0))();
    iStack_3c = unaff_ESI[param_1 + 399];
    uStack_40 = 0x480073;
    (**(code **)(*(int *)unaff_ESI[200] + 0xc))();
  }
  iStack_2c = unaff_ESI[0x18e];
  iStack_30 = 0x480087;
  (**(code **)(*(int *)unaff_ESI[200] + 0x2c))();
  ExceptionList = puStack_10;
  return;
}

