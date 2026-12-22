// rea decompile_all
// name: FUN_004a9d20
// address: 0x4a9d20
// body: available
// range: 0x4a9d20-0x4aa376 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004a9d20(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int in_ECX;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  float local_74;
  float local_70;
  float local_68;
  float local_64;
  
  FUN_0049f680(param_1,param_2,param_3);
  if (*(int *)(in_ECX + 0x330) == 0) {
    iVar4 = FUN_004a9730();
    if (*(int *)(in_ECX + 0x224) != 4) {
      if (iVar4 == *(int *)(in_ECX + 0x224)) {
        *(int *)(in_ECX + 0x334) = iVar4;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(int *)(in_ECX + 0x344) = (*(char *)(DAT_0062f8c0 + 0x44 + iVar4) + 2) * 0x32;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        *(undefined4 *)(in_ECX + 0x338) = *(undefined4 *)(DAT_0062f8c0 + 0x34);
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        iVar5 = DAT_0062f8c0;
        if (DAT_0062f8bc == 0) {
          FUN_005c393c();
        }
        if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
          FUN_005c393c();
        }
        iVar5 = *(int *)(iVar5 + 0x34);
        iVar4 = *(int *)(in_ECX + 0xe8 +
                        ((int)*(char *)(DAT_0062f8c0 + 0x44 + iVar4) + iVar4 * 0x18) * 4);
        *(undefined4 *)(in_ECX + 0x348) = 0;
        *(undefined4 *)(in_ECX + 0x340) = 0;
        *(int *)(in_ECX + 0x33c) = iVar5 - iVar4;
        *(undefined4 *)(in_ECX + 0x330) = 1;
        FUN_004aa510();
        FUN_004aa480();
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        fVar2 = local_64 + local_70;
        fVar3 = local_68 + local_74;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x41f00000,DAT_0062b904,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0x3f800000;
        *(undefined4 *)(iVar4 + 0x1c) = 0;
        *(undefined4 *)(iVar4 + 0x20) = 0;
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x41f00000,DAT_0062b904,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0;
        *(undefined4 *)(iVar4 + 0x1c) = 0x3f800000;
        *(undefined4 *)(iVar4 + 0x20) = 0;
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x41f00000,DAT_0062b904,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0;
        *(undefined4 *)(iVar4 + 0x1c) = 0;
        *(undefined4 *)(iVar4 + 0x20) = 0x3f800000;
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x42c80000,DAT_0062b908,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0x3f800000;
        *(undefined4 *)(iVar4 + 0x1c) = 0x3f666666;
        *(undefined4 *)(iVar4 + 0x20) = 0;
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x42c80000,DAT_0062b908,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0;
        *(undefined4 *)(iVar4 + 0x1c) = 0x3f800000;
        *(undefined4 *)(iVar4 + 0x20) = 0x3f666666;
        iVar4 = FUN_004320c0();
        uVar8 = 0;
        uVar7 = 700;
        uVar6 = 500;
        FUN_0041f940(local_68,local_64,fVar3,fVar2);
        FUN_00432100(0x42c80000,DAT_0062b908,uVar6,uVar7,uVar8);
        *(undefined4 *)(iVar4 + 0x18) = 0x3f666666;
        *(undefined4 *)(iVar4 + 0x1c) = 0;
        *(undefined4 *)(iVar4 + 0x20) = 0x3f800000;
        FUN_004a9630();
      }
      iVar5 = *(int *)(in_ECX + 0x224) * 0x60;
      iVar4 = iVar5 + 0xa4 + in_ECX;
      if (*(int *)(iVar5 + 0x100 + in_ECX) != 0) {
        *(undefined4 *)(iVar4 + 0x5c) = 0;
        piVar1 = (int *)(*(int *)(iVar4 + 0x3c) + 0x20);
        *piVar1 = *piVar1 + -2;
        piVar1 = (int *)(*(int *)(iVar4 + 0x3c) + 0x24);
        *piVar1 = *piVar1 + -2;
      }
      *(undefined4 *)(in_ECX + 0x224) = 4;
    }
  }
  return;
}

