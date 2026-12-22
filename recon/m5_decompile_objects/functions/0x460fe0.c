// rea decompile_all
// name: FUN_00460fe0
// address: 0x460fe0
// body: available
// range: 0x460fe0-0x4613ed inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


uint FUN_00460fe0(void)

{
  byte bVar1;
  float fVar2;
  uint uVar3;
  int in_ECX;
  undefined4 uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  float local_78;
  undefined1 auStack_74 [8];
  undefined1 auStack_6c [12];
  undefined4 uStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  iVar5 = *(int *)(*(int *)(in_ECX + 0x70) + 0x170);
  if ((*(int *)(iVar5 + 0x5c) != 0) && (*(int *)(in_ECX + 0x398) == 0)) {
    (**(code **)(**(int **)(iVar5 + 0x5c) + 0x60))(&local_78);
    (**(code **)(**(int **)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c) + 0x68))
              (auStack_74,auStack_6c);
    FUN_004613f0();
    uVar3 = FUN_004613f0();
    return uVar3;
  }
  *(float *)(*(int *)(in_ECX + 0x278) + 0x14) = -*(float *)(*(int *)(in_ECX + 0x70) + 0x108);
  *(float *)(*(int *)(in_ECX + 0x278) + 0x18) = -*(float *)(*(int *)(in_ECX + 0x70) + 0x10c);
  (**(code **)**(undefined4 **)(in_ECX + 0x278))();
  uVar3 = *(uint *)(in_ECX + 0x398);
  if (uVar3 != 1) {
    if (uVar3 == 2) {
      iVar5 = 5;
      do {
        FUN_00460b70();
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
      uVar3 = FUN_00470770();
      if (*(int *)(in_ECX + 0x260) == 0) {
        *(undefined4 *)(in_ECX + 0x398) = 3;
        uVar3 = FUN_004086f0("WIN_FINISH_DESTRUCTION",0x3f800000);
        return uVar3;
      }
    }
    else if (uVar3 == 3) {
      *(int *)(in_ECX + 0x394) = *(int *)(in_ECX + 0x394) + 10;
      if (*(char *)(in_ECX + 0x38c) == '\0') {
        if (*(int *)(in_ECX + 0x390) != 0) {
          uVar3 = *(int *)(in_ECX + 0x390) - 1;
          *(uint *)(in_ECX + 0x390) = uVar3;
          return uVar3;
        }
        *(undefined1 *)(in_ECX + 0x38c) = 1;
        *(undefined4 *)(in_ECX + 0x388) = 0;
        uVar3 = 0;
      }
      else {
        local_78 = *(float *)(in_ECX + 0x388) + 10.0;
        *(float *)(in_ECX + 0x388) = local_78;
        uVar3 = (uint)(ushort)((ushort)(local_78 < 2000.0) << 8 | (ushort)NAN(local_78) << 10 |
                              (ushort)(local_78 == 2000.0) << 0xe);
        if (local_78 >= 2000.0 && (local_78 == 2000.0) == 0) {
          *(undefined1 *)(in_ECX + 0x38c) = 0;
          iVar5 = FUN_004095d0(4000);
          *(int *)(in_ECX + 0x390) = ((iVar5 + 500) * 100) / 1000;
          return (iVar5 + 500) * 0x6666666c;
        }
      }
    }
    return uVar3;
  }
  if (*(uint *)(*(int *)(in_ECX + 0x230) + 0x228) < 1000) {
    return 1;
  }
  FUN_004086f0("WIN_START_DESTRUCTION",0x3f800000);
  *(undefined4 *)(in_ECX + 0x398) = 2;
  bVar1 = *(byte *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x141a);
  if (bVar1 != 0) {
    if (bVar1 < 3) {
      uVar4 = DAT_0062b8e0;
      goto LAB_00461138;
    }
    if (bVar1 == 3) {
      uVar4 = DAT_0062b8ec;
      goto LAB_00461138;
    }
  }
  uVar4 = DAT_0062b8d4;
LAB_00461138:
  uStack_30 = 0xc0000000;
  uVar10 = 500;
  uVar9 = 500;
  uStack_28 = 0;
  uVar8 = 1000;
  uStack_2c = 0xbf800000;
  uStack_34 = 2;
  uStack_60 = 1;
  uStack_24 = 0;
  fVar2 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
  fStack_5c = *(float *)(in_ECX + 0x1c) * 0.25 + fVar2;
  local_78 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x20);
  fStack_54 = (*(float *)(in_ECX + 0x1c) * 0.5 + fVar2) - fStack_5c;
  fStack_50 = local_78 - local_78;
  uVar6 = 0x42c80000;
  uVar7 = uVar4;
  fStack_58 = local_78;
  FUN_004320c0(0x42c80000,uVar4,1000,500,500);
  FUN_00432100(uVar6,uVar7,uVar8,uVar9,uVar10);
  uStack_30 = 0;
  uStack_34 = 2;
  uStack_60 = 1;
  uStack_28 = 0x40000000;
  uVar9 = 500;
  uStack_2c = 0xbf800000;
  uStack_24 = 0;
  fVar2 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
  fStack_5c = *(float *)(in_ECX + 0x1c) * 0.5 + fVar2;
  local_78 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10) + *(float *)(in_ECX + 0x20);
  fStack_54 = (*(float *)(in_ECX + 0x1c) * 0.75 + fVar2) - fStack_5c;
  fStack_50 = local_78 - local_78;
  uVar8 = 500;
  uVar6 = 1000;
  uVar7 = 0x42c80000;
  fStack_58 = local_78;
  FUN_004320c0(0x42c80000,uVar4,1000,500,500);
  FUN_00432100(uVar7,uVar4,uVar6,uVar8,uVar9);
  iVar5 = *(int *)(*(int *)(in_ECX + 0x70) + 0x170);
  *(char *)(iVar5 + 0x3c) = *(char *)(iVar5 + 0x3c) + '\x01';
  *(undefined4 *)(iVar5 + 0x40) = 200;
  *(undefined4 *)(iVar5 + 0x44) = 200;
  *(undefined4 *)(iVar5 + 0x50) = 0x40000000;
  *(undefined4 *)(iVar5 + 0x54) = 0x40000000;
  *(undefined4 *)(iVar5 + 0x48) = 0;
  *(undefined4 *)(iVar5 + 0x4c) = 0;
  return iVar5 + 0xc;
}

