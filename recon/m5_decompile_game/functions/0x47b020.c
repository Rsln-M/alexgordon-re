// rea decompile_all
// name: FUN_0047b020
// address: 0x47b020
// body: available
// range: 0x47b020-0x47b329 inclusive
// range: 0x47b330-0x47b576 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_0047b020(void)

{
  byte bVar1;
  int iVar2;
  code *pcVar3;
  bool bVar4;
  bool bVar5;
  char cVar6;
  uint uVar7;
  int *piVar8;
  int *in_ECX;
  int iVar9;
  int *piVar10;
  int iVar11;
  uint uVar12;
  undefined4 uVar13;
  int iStack_c;
  
  if (((DAT_00628b04 == 0) && (*(int *)(DAT_0062f234 + 0x674) != 0)) &&
     (*(int *)(*(int *)(DAT_0062f234 + 0x638) + 0x88) == 1)) {
    return;
  }
  FUN_0049f4a0();
  if (DAT_0062f219 != '\0') {
    return;
  }
  if (in_ECX[0x3f] != 0) {
    cVar6 = (**(code **)(in_ECX[0x28] + 0x58))();
    if (cVar6 == '\0') {
      *(undefined1 *)(in_ECX[0x3f] + 0x28e) = 0;
    }
    else {
      *(undefined1 *)(in_ECX[0x3f] + 0x28e) = 1;
    }
  }
  if (((*(int *)(DAT_0062f238 + 0x38) == 5) || (*(int *)(DAT_0062f238 + 0x1c) == 0)) ||
     (iVar9 = *(int *)(DAT_0062f238 + 0x20) - *(int *)(DAT_0062f238 + 0x1c), iVar11 = iVar9 >> 0x1f,
     iVar9 / 0x3c + iVar11 == iVar11)) {
    if ((char)in_ECX[0x5f9] == '\0') {
      if ((in_ECX[0x24] == 0) || (in_ECX[0x25] - in_ECX[0x24] >> 2 == 0)) {
        FUN_005c393c();
      }
      *(undefined4 *)(*(int *)in_ECX[0x24] + 0x4c) = 0;
      (**(code **)(*(int *)in_ECX[0x534] + 0x34))(0);
      (**(code **)(*(int *)in_ECX[0x533] + 0x34))(1);
      (**(code **)(*(int *)in_ECX[0x535] + 0x34))(1);
      *(undefined1 *)(in_ECX + 0x5f9) = 1;
    }
  }
  else {
    FUN_00486de0();
    if ((*(char *)((int)in_ECX + 0x14e1) != '\0') && (*(int *)(in_ECX[0x534] + 0x108) != 2)) {
      FUN_004870e0();
    }
  }
  iVar11 = in_ECX[0x3f];
  if (((iVar11 != 0) && (*(int *)(iVar11 + 0xeec) == 0)) && (*(int *)(iVar11 + 0xee8) == 0)) {
    in_ECX[0x29] = in_ECX[0x29] + 10;
  }
  if (in_ECX[0x545] != 0) {
    FUN_00518a40();
    iVar11 = in_ECX[0x3f];
  }
  if (iVar11 != 0) {
    FUN_0041c160();
  }
  FUN_00410590(in_ECX + 0x28);
  FUN_0042c280(in_ECX[0x5f8]);
  FUN_004888d0();
  uVar12 = 0;
  bVar4 = false;
  if (in_ECX[0x58e] != 0) {
    do {
      piVar10 = *(int **)(in_ECX[0x58c] + uVar12 * 4);
      bVar1 = *(byte *)(piVar10 + 0xb);
      if ((((bVar1 & 4) != 0) && (piVar10[7] != 0)) && (*(int *)(piVar10[7] + 4) != 0)) {
        if ((bVar1 & 2) == 0) {
          if ((bVar1 & 1) == 0) {
            FUN_004015b0();
          }
          else {
            FUN_00401540();
          }
        }
        else if ((bVar1 & 1) == 0) {
          piVar8 = piVar10 + 8;
          *piVar8 = *piVar8 - piVar10[10];
          piVar10[0xd] = piVar10[0xc];
          if (*piVar8 < 0) {
            piVar10[8] = 0;
            piVar10[0xc] = piVar10[0xc] + 1;
          }
        }
        else {
          FUN_00401580();
        }
      }
      *piVar10 = *piVar10 + -10;
      if (*piVar10 == 0) {
        uVar7 = 0;
        if (in_ECX[0x58e] != 0) {
          piVar10 = (int *)in_ECX[0x58c];
          do {
            if (*piVar10 == *(int *)(in_ECX[0x58c] + uVar12 * 4)) goto LAB_0047b2b4;
            uVar7 = uVar7 + 1;
            piVar10 = piVar10 + 1;
          } while (uVar7 < (uint)in_ECX[0x58e]);
        }
        uVar7 = 0xffffffff;
LAB_0047b2b4:
        *(undefined4 *)(in_ECX[0x58c] + uVar7 * 4) = 0;
        bVar4 = true;
      }
      uVar12 = uVar12 + 1;
    } while (uVar12 < (uint)in_ECX[0x58e]);
    if (bVar4) {
      FUN_00405f10();
    }
  }
  bVar5 = true;
  bVar4 = true;
  piVar10 = in_ECX + 0x53b;
  iStack_c = 3;
  do {
    iVar9 = piVar10[1];
    iVar2 = *piVar10;
    iVar11 = iVar9 + 10;
    piVar10[1] = iVar11;
    if (((-1 < iVar2) && (iVar9 <= iVar2)) && (iVar2 < iVar11)) {
      FUN_00489ce0();
    }
    iVar11 = 0;
    if (0 < piVar10[-2]) {
      do {
        FUN_00489f60();
        iVar11 = iVar11 + 1;
      } while (iVar11 < piVar10[-2]);
    }
    iVar11 = piVar10[-2];
    iVar9 = 0;
    if (0 < iVar11) {
      piVar8 = (int *)(piVar10[-1] + 0xf4);
      do {
        if (*piVar8 != 2) {
          bVar4 = false;
          break;
        }
        iVar9 = iVar9 + 1;
        piVar8 = piVar8 + 0x3e;
      } while (iVar9 < iVar11);
    }
    iVar9 = 0;
    if (0 < iVar11) {
      piVar8 = (int *)(piVar10[-1] + 0xf4);
      do {
        if (*piVar8 != 4) {
          bVar5 = false;
          break;
        }
        iVar9 = iVar9 + 1;
        piVar8 = piVar8 + 0x3e;
      } while (iVar9 < iVar11);
    }
    piVar10 = piVar10 + 4;
    iStack_c = iStack_c + -1;
  } while (iStack_c != 0);
  iVar11 = in_ECX[0x589];
  if (*(char *)(in_ECX[0x3f] + 0x552) == '\0') {
    if (0 < iVar11) {
      iVar11 = iVar11 + -1;
      goto LAB_0047b3d2;
    }
  }
  else if (iVar11 < 0x14) {
    iVar11 = iVar11 + 1;
LAB_0047b3d2:
    in_ECX[0x589] = iVar11;
  }
  switch(in_ECX[0x545]) {
  case 1:
    if ((!bVar4) || (*(char *)((int)in_ECX + 0x14e1) == '\0')) goto switchD_0047b3ea_default;
    FUN_0047cd80();
    if ((*(char *)((int)in_ECX + 0x14b9) == '\0') || (DAT_00628b04 != 0)) {
      pcVar3 = *(code **)in_ECX[0x28];
      in_ECX[0x545] = 0;
      (*pcVar3)();
      goto switchD_0047b3ea_default;
    }
    break;
  case 2:
    if (((*(char *)((int)in_ECX + 0x14e1) == '\0') || (!bVar4)) && (!bVar5))
    goto switchD_0047b3ea_default;
    if (DAT_00628b04 == 0) {
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x34) = 0;
      if (DAT_0062f8bc == 0) {
        FUN_005c393c();
      }
      if (DAT_0062f8c0 == *(int *)(DAT_0062f8bc + 4)) {
        FUN_005c393c();
      }
      *(undefined4 *)(DAT_0062f8c0 + 0x38) = 3;
    }
    uVar13 = 10;
    goto LAB_0047b481;
  case 3:
  case 4:
  case 5:
    if (((char)in_ECX[0x588] != '\0') ||
       ((((*(char *)((int)in_ECX + 0x14e1) == '\0' || (!bVar4)) && (!bVar5)) || (DAT_00628b04 != 0))
       )) goto switchD_0047b3ea_default;
    if (*(char *)((int)in_ECX + 0x14b9) == '\0') {
      FUN_0047bb60();
      goto switchD_0047b3ea_default;
    }
    break;
  case 6:
    if (((*(char *)((int)in_ECX + 0x14e1) == '\0') || (!bVar4)) && (!bVar5))
    goto switchD_0047b3ea_default;
    if (DAT_00628b04 == 0) {
      FUN_0047b8a0();
      FUN_0047b590();
    }
    uVar13 = 9;
LAB_0047b481:
    FUN_0047ff00(uVar13);
  default:
    goto switchD_0047b3ea_default;
  }
  FUN_0047b9b0();
switchD_0047b3ea_default:
  pcVar3 = *(code **)(*in_ECX + 0x44);
  *(undefined1 *)((int)in_ECX + 0x14e1) = 0;
  (*pcVar3)();
  return;
}

