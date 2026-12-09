// rea decompile_all
// name: FUN_00429b00
// address: 0x429b00
// body: available
// range: 0x429b00-0x42aa35 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00429b00(void)

{
  float fVar1;
  undefined1 in_AL;
  int iVar2;
  int in_ECX;
  float10 fVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  
  switch(in_AL) {
  case 2:
    FUN_004320c0();
    fVar3 = (float10)FUN_005deba0();
    uVar6 = 0;
    uVar4 = 500;
    uVar5 = 700;
    FUN_0041fb10(0,0xc0000000,0x3f800000,0x40000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                 *(float *)(in_ECX + 0x1c) * 0.5,
                 *(float *)(in_ECX + 0x20) * 0.5 +
                 *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10),0,(float)fVar3 * 0.5,
                 0x3f800000,0x3f800000);
    FUN_00432100(0x41a00000,DAT_0062b868,uVar5,uVar4,uVar6);
    FUN_00410d40();
    FUN_00410d40();
    FUN_00410d40();
    FUN_00410d40();
    FUN_004320c0();
    fVar1 = (float)fVar3 * 0.25;
    uVar6 = 0;
    uVar4 = 0xfa;
    uVar5 = 500;
    FUN_0041fb10(0,0xbf800000,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                 *(float *)(in_ECX + 0x1c) * 0.5,
                 *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                 *(float *)(in_ECX + 0x20) * 0.5,0,fVar1,0x3f800000,0x3f800000);
    FUN_00432100(0x42c80000,DAT_0062b87c,uVar5,uVar4,uVar6);
    FUN_004320c0();
    uVar6 = 0;
    uVar4 = 0xfa;
    uVar5 = 500;
    FUN_0041fb10(0,0xbf800000,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                 *(float *)(in_ECX + 0x1c) * 0.5,
                 *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                 *(float *)(in_ECX + 0x20) * 0.5,0,fVar1,0x3f800000,0x3f800000);
    FUN_00432100(0x42480000,DAT_0062b880,uVar5,uVar4,uVar6);
    return;
  default:
    goto switchD_00429b23_caseD_3;
  case 4:
    FUN_004086f0("BOMB_EXPLOSON_1",0x3f800000);
    uVar8 = 0;
    uVar7 = 200;
    uVar6 = 800;
    FUN_0041fb10(0,0xbf8ccccd,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x41000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41f00000;
    uVar5 = DAT_0062b8b8;
    FUN_004320c0(0x41f00000,DAT_0062b8b8,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 200;
    uVar6 = 800;
    FUN_0041fb10(0,0xbf8ccccd,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x41000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41f00000;
    uVar5 = DAT_0062b8b0;
    FUN_004320c0();
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 200;
    uVar6 = 800;
    FUN_0041fb10(0,0,0x3f800000,0x40400000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x42000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x43480000;
    uVar5 = DAT_0062b8b4;
    FUN_004320c0();
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 0;
    uVar6 = 200;
    uVar4 = 0x3f800000;
    uVar5 = DAT_0062b8ac;
    FUN_004320c0();
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
  case 1:
    iVar2 = FUN_004320c0();
    fVar3 = (float10)FUN_005deba0();
    uVar6 = 0;
    uVar4 = 500;
    uVar5 = 700;
    FUN_0041fb10(*(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                 *(float *)(in_ECX + 0x1c) * 0.5,
                 *(float *)(in_ECX + 0x20) * 0.5 +
                 *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10),0,(float)fVar3 * 0.5,
                 0x3f800000,0x3f800000);
    FUN_00432100(0x41f00000,DAT_0062b884,uVar5,uVar4,uVar6);
    if (*(int *)(iVar2 + 0xa4) < 5) {
      *(undefined4 *)(iVar2 + 0xa8 + *(int *)(iVar2 + 0xa4) * 4) = DAT_0062b888;
      *(int *)(iVar2 + 0xa4) = *(int *)(iVar2 + 0xa4) + 1;
    }
    if (*(int *)(iVar2 + 0xa4) < 5) {
      *(undefined4 *)(iVar2 + 0xa8 + *(int *)(iVar2 + 0xa4) * 4) = DAT_0062b88c;
      *(int *)(iVar2 + 0xa4) = *(int *)(iVar2 + 0xa4) + 1;
    }
    FUN_004320c0();
    uVar6 = 0;
    uVar4 = 0xfa;
    uVar5 = 500;
    FUN_0041fb10(*(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc) +
                 *(float *)(in_ECX + 0x1c) * 0.5,
                 *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) +
                 *(float *)(in_ECX + 0x20) * 0.5,0,(float)fVar3 * 0.25,0x3f800000,0x3f800000);
    FUN_00432100(0x43480000,DAT_0062b890,uVar5,uVar4,uVar6);
    return;
  case 5:
    uVar8 = 0;
    uVar7 = 0xfa;
    uVar6 = 300;
    FUN_0041fb10(0,0xbf8ccccd,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x41000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41700000;
    uVar5 = DAT_0062b944;
    FUN_004320c0(0x41700000,DAT_0062b944,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 0xfa;
    uVar6 = 0xfa;
    FUN_0041fb10(0,0xc0000000,0,0x3fc00000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x42000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x43480000;
    uVar5 = DAT_0062b940;
    FUN_004320c0(0x43480000,DAT_0062b940,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    return;
  case 6:
    uVar8 = 0;
    uVar7 = 500;
    uVar6 = 500;
    FUN_0041fb10(0,0xbe800000,0,0x3f000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 64.0,0,0x41800000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b94c;
    FUN_004320c0(0x41200000,DAT_0062b94c,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 0xfa;
    uVar6 = 0xfa;
    FUN_0041fb10(0,0xbf800000,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 64.0,0,0x42000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x43480000;
    uVar5 = DAT_0062b948;
    FUN_004320c0(0x43480000,DAT_0062b948,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    return;
  case 7:
    uVar8 = 0;
    uVar7 = 500;
    uVar6 = 500;
    FUN_0041fb10(0xbe4ccccd,0xbe800000,0,0x3f000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 32.0,0,0x41800000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b95c;
    FUN_004320c0(0x41200000,DAT_0062b95c,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 500;
    uVar6 = 500;
    FUN_0041fb10(0x3e4ccccd,0xbe800000,0,0x3f000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 32.0,0,0x41800000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b960;
    FUN_004320c0();
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 0xfa;
    uVar6 = 0xfa;
    FUN_0041fb10(0,0xbf800000,0,0x3f800000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 32.0,0,0x42000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x43480000;
    uVar5 = DAT_0062b958;
    FUN_004320c0();
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    return;
  case 8:
    uVar8 = 0;
    uVar7 = 500;
    uVar6 = 500;
    FUN_0041fb10(0xbe4ccccd,0xbe800000,0,0x3f000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x41800000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b950;
    FUN_004320c0(0x41200000,DAT_0062b950,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    uVar8 = 0;
    uVar7 = 500;
    uVar6 = 500;
    FUN_0041fb10(0x3e4ccccd,0xbe800000,0,0x3f000000,0x3f800000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(undefined4 *)(in_ECX + 0x10),0,0x41800000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b954;
    FUN_004320c0(0x41200000,DAT_0062b954,uVar6,uVar7,uVar8);
    break;
  case 9:
    uVar8 = 0;
    uVar7 = 200;
    uVar6 = 400;
    FUN_0041fb10(0,0xc0200000,0,0x3fc00000,0x3f000000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 32.0,0,0x41000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x41200000;
    uVar5 = DAT_0062b964;
    FUN_004320c0(0x41200000,DAT_0062b964,uVar6,uVar7,uVar8);
    FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
    return;
  case 10:
    uVar8 = 0;
    uVar7 = 200;
    uVar6 = 400;
    FUN_0041fb10(0,0xc0200000,0,0x3fc00000,0x3f000000,0x3f800000);
    FUN_0041fb10(*(undefined4 *)(in_ECX + 0xc),*(float *)(in_ECX + 0x10) + 32.0,0,0x41000000,
                 0x3f800000,0x3f800000);
    uVar4 = 0x42200000;
    uVar5 = DAT_0062b970;
    FUN_004320c0(0x42200000,DAT_0062b970,uVar6,uVar7,uVar8);
  }
  FUN_00432100(uVar4,uVar5,uVar6,uVar7,uVar8);
switchD_00429b23_caseD_3:
  return;
}

