// rea decompile_all
// name: FUN_0044f080
// address: 0x44f080
// body: available
// range: 0x44f080-0x44f6c8 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0044f080(void)

{
  float fVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  char cVar5;
  uint uVar6;
  int iVar7;
  int in_ECX;
  float10 fVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  FUN_00441410();
  if ((*(char *)(in_ECX + 0x236) != '\0') && (*(int *)(in_ECX + 0x250) != 0x10)) {
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    return;
  }
  *(int *)(in_ECX + 0x2b0) = *(int *)(in_ECX + 0x2b0) + 10;
  uVar2 = *(uint *)(in_ECX + 0x2b0);
  switch(*(undefined4 *)(in_ECX + 0x250)) {
  case 0:
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_004086f0(*(int *)(in_ECX + 0x2d8) + 0x305,0x3f800000);
    }
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if ((*(char *)(in_ECX + 0x237) == '\0') &&
       (cVar5 = FUN_0044aab0(*(undefined4 *)(*(int *)(in_ECX + 0x2d8) + 0x298)), cVar5 != '\0')) {
      FUN_0044e6e0();
    }
    break;
  case 1:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044e7c0();
    }
    break;
  case 2:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044e800(0);
    }
    break;
  case 3:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(char *)(in_ECX + 0x2b8) == '\0') {
      uVar6 = *(uint *)(in_ECX + 0x2ac);
    }
    else {
      uVar6 = *(uint *)(in_ECX + 0x22c);
    }
    if (uVar6 < uVar2) {
      *(undefined1 *)(in_ECX + 0x2cc) = 0;
      *(undefined1 *)(in_ECX + 0x2b8) = 0;
      cVar5 = FUN_0044ef80();
      if ((cVar5 == '\0') || (cVar5 = FUN_00450140(), cVar5 == '\0')) {
        if (*(short *)(in_ECX + 0x228) != 0) {
          iVar7 = FUN_0044b2b0();
          *(uint *)(in_ECX + 0x2c8) = (uint)(iVar7 != 1);
          if ((iVar7 != 1) == 1) {
            uVar9 = 0x3f800000;
          }
          else {
            uVar9 = 0xbf800000;
          }
          fVar8 = (float10)FUN_004500c0();
          cVar5 = FUN_00441380(uVar9,(float)fVar8);
          if (cVar5 != '\0') {
            *(uint *)(in_ECX + 0x2c8) = (uint)(*(int *)(in_ECX + 0x2c8) != 1);
          }
          iVar7 = (uint)(*(int *)(in_ECX + 0x2c8) == 1) * 2 + -1;
          if ((iVar7 != 0) && (*(int *)(in_ECX + 0x2b4) != iVar7)) {
            *(int *)(in_ECX + 0x2b4) = iVar7;
            FUN_004100c0(0 < iVar7);
          }
        }
        cVar5 = *(char *)(*(int *)(in_ECX + 0x2d8) + 0x2a4);
        if ((cVar5 == '\0') || (cVar4 = FUN_00450100(), cVar4 == '\0')) {
          FUN_0044e840();
        }
        else {
          *(char *)(in_ECX + 0x2c4) = cVar5 + -1;
          FUN_0044e970();
        }
      }
      else {
        FUN_0044e750();
      }
    }
    else if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      uVar10 = 0;
      uVar9 = 1;
      FUN_0044a710(1,0);
      FUN_0040e840(in_ECX,uVar9,uVar10);
    }
    cVar5 = FUN_0044ee90(1,*(undefined1 *)(in_ECX + 0x2cc),1);
    if (cVar5 != '\0') {
      *(undefined1 *)(in_ECX + 0x2b8) = 0;
    }
    break;
  case 4:
    cVar5 = FUN_0044ee90(0,0,0);
    if (cVar5 == '\0') {
      FUN_0044b460();
    }
    break;
  case 5:
    FUN_0044b360();
    cVar5 = FUN_0044ee90(0,0,0);
    if ((cVar5 == '\0') && (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204))) {
      FUN_0044e800(1);
    }
    break;
  case 6:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) == *(int *)(in_ECX + 0x204)) break;
    goto LAB_0044f4ad;
  case 7:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044ecb0();
    }
    break;
  case 8:
    FUN_0044b170();
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044ed10();
    }
    break;
  case 9:
    FUN_0044b170();
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044ed70();
    }
    break;
  case 10:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044edb0();
    }
    break;
  case 0xb:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if ((*(int *)(in_ECX + 0x200) == *(int *)(in_ECX + 0x204)) ||
       (uVar2 <= *(uint *)(*(int *)(in_ECX + 0x2d8) + 0x294))) break;
LAB_0044f4ad:
    cVar5 = FUN_0044ab10(1,1);
    if (cVar5 == '\0') {
      FUN_0044eb90();
    }
    else {
      FUN_0044ec30();
    }
    break;
  case 0xc:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if ((*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) &&
       (cVar5 = FUN_0044ee90(0,0,0), cVar5 == '\0')) {
      FUN_0044e800(0);
    }
    break;
  case 0xd:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044ea30();
    }
    break;
  case 0xe:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      FUN_0044ea70();
    }
    break;
  case 0xf:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x2d8) + 0x28c) * *(float *)(in_ECX + 0x1d0);
    if ((*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) &&
       (*(uint *)(*(int *)(in_ECX + 0x2d8) + 0x290) <= uVar2)) {
      if (*(char *)(in_ECX + 0x2c4) == '\0') {
        cVar5 = FUN_0044ee90(0,0,0);
        if (cVar5 == '\0') {
          FUN_0044efb0();
        }
      }
      else {
        *(char *)(in_ECX + 0x2c4) = *(char *)(in_ECX + 0x2c4) + -1;
        FUN_0044e970();
      }
    }
    break;
  case 0x10:
    cVar5 = FUN_00406230();
    if (cVar5 == '\0') {
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
    }
  }
  iVar7 = *(int *)(in_ECX + 0x250);
  if ((6 < iVar7) && (iVar7 < 0xc)) {
    *(int *)(in_ECX + 0x2d0) = *(int *)(in_ECX + 0x2d0) + 10;
  }
  iVar3 = *(int *)(in_ECX + 0x2d8);
  fVar1 = *(float *)(iVar3 + 0x23c);
  *(bool *)(in_ECX + 0x234) = iVar7 != 0x10;
  *(float *)(in_ECX + 0x1d4) = fVar1 + *(float *)(in_ECX + 0x1d4);
  *(bool *)(in_ECX + 0x235) = iVar7 == 0;
  if ((*(char *)(iVar3 + 0x288) == '\0') &&
     (((*(char *)(iVar3 + 0x289) == '\0' || (iVar7 < 8)) || (0xc < iVar7)))) {
    *(undefined1 *)(in_ECX + 0x233) = 0;
    return;
  }
  *(undefined1 *)(in_ECX + 0x233) = 1;
  return;
}

