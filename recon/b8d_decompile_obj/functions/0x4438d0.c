// rea decompile_all
// name: FUN_004438d0
// address: 0x4438d0
// body: available
// range: 0x4438d0-0x4441e1 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_004438d0(void)

{
  float fVar1;
  short sVar2;
  float fVar3;
  char cVar4;
  undefined1 uVar5;
  int iVar6;
  uint3 uVar8;
  int iVar7;
  int in_ECX;
  uint uVar9;
  float10 fVar10;
  float local_18;
  
  FUN_00441410();
  *(int *)(in_ECX + 0x25c) = *(int *)(in_ECX + 0x25c) + 10;
  iVar6 = FUN_004410c0(*(undefined4 *)(*(int *)(in_ECX + 0x284) + 0x174),0);
  if (*(char *)(in_ECX + 0x1e8) == '\x02') {
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      fVar1 = *(float *)(in_ECX + 0x268);
      uVar8 = (uint3)(CONCAT22((short)((uint)iVar6 >> 0x10),
                               (ushort)(0.0 < fVar1) << 8 | (ushort)NAN(fVar1) << 10 |
                               (ushort)(fVar1 == 0.0) << 0xe) >> 8);
      if (0.0 < fVar1) {
        iVar6 = CONCAT31(uVar8,1);
      }
      else {
        iVar6 = (uint)uVar8 << 8;
      }
      FUN_004100c0(iVar6);
      FUN_00443670();
      if ((*(int *)(in_ECX + 600) == 4) && (cVar4 = FUN_00447b20(), cVar4 != '\0')) {
        FUN_004437e0();
      }
    }
  }
  else if (*(char *)(in_ECX + 0x1e8) == '\x03') {
    if (*(int *)(in_ECX + 0x200) != *(int *)(in_ECX + 0x204)) {
      if (iVar6 == 0) {
        FUN_004086f0(*(int *)(in_ECX + 0x284) + 0xf0,0x3f800000);
      }
      else {
        FUN_00443670();
      }
    }
  }
  else if ((((*(float *)(in_ECX + 0x268) == (float)iVar6) &&
            (*(int *)(*(int *)(in_ECX + 0x284) + 0x9c) != 0)) && (*(int *)(in_ECX + 600) != 5)) &&
          (((*(int *)(in_ECX + 600) != 6 && (*(char *)(in_ECX + 0x236) == '\0')) &&
           (*(char *)(in_ECX + 0x237) == '\0')))) {
    FUN_0040e840(in_ECX,1,0);
    FUN_004086f0(*(int *)(in_ECX + 0x284) + 0xf0,0x3f800000);
  }
  local_18 = 0.0;
  if ((*(char *)(*(int *)(in_ECX + 0x284) + 0x191) != '\0') &&
     ((*(int *)(in_ECX + 600) == 5 || (*(int *)(in_ECX + 600) == 6)))) {
    if (0.0 <= *(float *)(in_ECX + 0x268)) {
      fVar10 = (float10)FUN_005deb8a();
      local_18 = (-(float)fVar10 * 180.0) / 3.1415927;
    }
    else {
      fVar10 = (float10)FUN_005deb8a();
      local_18 = ((float)fVar10 * 180.0) / 3.1415927 + 3.1415927;
    }
  }
  iVar6 = -1;
  fVar1 = local_18 - *(float *)(in_ECX + 0x278);
  if (5.0 <= ABS(fVar1)) {
    if (fVar1 == 0.0) {
      local_18 = 0.0;
    }
    else if (fVar1 <= 0.0) {
      local_18 = -NAN;
    }
    else {
      local_18 = 1.4013e-45;
    }
    local_18 = (float)(int)local_18 * 5.0 + *(float *)(in_ECX + 0x278);
  }
  iVar7 = *(int *)(in_ECX + 600);
  *(float *)(in_ECX + 0x278) = local_18;
  if (((iVar7 != 7) && (iVar7 != 5)) && (iVar7 != 6)) {
    FUN_00443450();
  }
  switch(*(undefined4 *)(in_ECX + 600)) {
  case 0:
    fVar1 = *(float *)(*(int *)(in_ECX + 0x284) + 0x154);
    *(float *)(in_ECX + 0x1d0) = fVar1 * *(float *)(in_ECX + 0x1d0);
    *(float *)(in_ECX + 0x1d4) = fVar1 * *(float *)(in_ECX + 0x1d4);
    if (*(char *)(in_ECX + 0x237) != '\0') break;
    goto LAB_00443cdc;
  case 1:
    fVar1 = *(float *)(*(int *)(in_ECX + 0x284) + 0x154);
    *(float *)(in_ECX + 0x1d0) = fVar1 * *(float *)(in_ECX + 0x1d0);
    *(float *)(in_ECX + 0x1d4) = fVar1 * *(float *)(in_ECX + 0x1d4);
    if (*(char *)(in_ECX + 0x1e8) == '\x02') break;
    if ((*(char *)(in_ECX + 0x1e8) != '\x03') && (cVar4 = FUN_00447b20(), cVar4 == '\0')) {
      if (*(float *)(in_ECX + 0x268) == 0.0) {
        iVar6 = 0;
      }
      else if (0.0 < *(float *)(in_ECX + 0x268)) {
        iVar6 = 1;
      }
      iVar7 = FUN_00441300();
      if (iVar7 != iVar6) {
        FUN_004436e0();
        break;
      }
    }
    if ((*(uint *)(in_ECX + 0x25c) <= (uint)*(ushort *)(in_ECX + 0x24e)) ||
       (((cVar4 = FUN_00444210(), cVar4 == '\0' && (cVar4 = FUN_00447b20(), cVar4 == '\0')) ||
        (*(char *)(in_ECX + 0x1e8) == '\x02')))) break;
    fVar1 = ABS(*(float *)(in_ECX + 0x1dc) -
                (*(float *)(in_ECX + 0x1cc) * 0.5 +
                *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10)));
    fVar3 = ABS(*(float *)(in_ECX + 0x1d4));
    goto LAB_00443c7c;
  case 2:
    if (*(uint *)(in_ECX + 0x25c) <= *(uint *)(in_ECX + 0x22c)) break;
    cVar4 = FUN_00447b20();
    if (cVar4 != '\0') {
      fVar1 = ABS(*(float *)(in_ECX + 0x1dc) -
                  (*(float *)(in_ECX + 0x1cc) * 0.5 +
                  *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10)));
      fVar3 = ABS(*(float *)(in_ECX + 0x1d4));
      goto LAB_00443c7c;
    }
LAB_00443cdc:
    cVar4 = FUN_00447b40();
    if (cVar4 == '\0') {
      FUN_004437a0();
    }
    else {
      FUN_00443740();
    }
    break;
  case 3:
    fVar1 = *(float *)(*(int *)(in_ECX + 0x284) + 0x154);
    *(float *)(in_ECX + 0x1d0) = fVar1 * *(float *)(in_ECX + 0x1d0);
    *(float *)(in_ECX + 0x1d4) = fVar1 * *(float *)(in_ECX + 0x1d4);
    if ((*(uint *)(in_ECX + 0x25c) <= (uint)*(ushort *)(in_ECX + 0x24e)) ||
       (*(int *)(in_ECX + 0x200) == *(int *)(in_ECX + 0x204))) break;
    cVar4 = FUN_00447b20();
    if (cVar4 == '\0') {
      FUN_00443740();
      break;
    }
    fVar1 = ABS(*(float *)(in_ECX + 0x1dc) -
                (*(float *)(in_ECX + 0x1cc) * 0.5 +
                *(float *)(in_ECX + 0x1c4) + *(float *)(in_ECX + 0x10)));
    fVar3 = ABS(*(float *)(in_ECX + 0x1d4));
LAB_00443c7c:
    if (fVar1 < fVar3 + *(float *)(in_ECX + 0x1cc)) {
      FUN_004437e0();
    }
    break;
  case 4:
    if (*(char *)(in_ECX + 0x236) == '\0') {
      *(float *)(in_ECX + 0x1d0) =
           *(float *)(*(int *)(in_ECX + 0x284) + 0x150) * *(float *)(in_ECX + 0x1d0);
      if ((*(char *)(in_ECX + 0x1e8) == '\x02') ||
         (iVar6 = FUN_004410c0((float)*(ushort *)(in_ECX + 0x252),0), iVar6 == 0)) {
        FUN_0041fa00(*(float *)(*(int *)(in_ECX + 0x284) + 0x158) * *(float *)(in_ECX + 0x268),
                     *(undefined4 *)(*(int *)(in_ECX + 0x284) + 0x160));
        if (((0.0 < *(float *)(in_ECX + 0x268)) &&
            (*(float *)(in_ECX + 0x264) < *(float *)(in_ECX + 0xc))) ||
           ((*(float *)(in_ECX + 0x268) < 0.0 &&
            (*(float *)(in_ECX + 0xc) < *(float *)(in_ECX + 0x260))))) {
          if (*(short *)(in_ECX + 0x24e) != 0) {
            *(undefined4 *)(in_ECX + 0x25c) = 0;
            *(undefined4 *)(in_ECX + 600) = 3;
          }
          FUN_004436e0();
        }
        else {
          cVar4 = FUN_00444210();
          if ((cVar4 != '\0') && (*(char *)(in_ECX + 0x1e8) != '\x02')) {
            FUN_004437e0();
          }
        }
      }
      else {
        FUN_0041fa00(*(float *)(*(int *)(in_ECX + 0x284) + 0x168) * *(float *)(in_ECX + 0x268),
                     *(undefined4 *)(*(int *)(in_ECX + 0x284) + 0x16c));
      }
    }
    else {
      fVar1 = *(float *)(*(int *)(in_ECX + 0x284) + 0x154);
      *(float *)(in_ECX + 0x1d0) = fVar1 * *(float *)(in_ECX + 0x1d0);
      *(float *)(in_ECX + 0x1d4) = fVar1 * *(float *)(in_ECX + 0x1d4);
    }
    break;
  case 5:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(in_ECX + 0x1d0) * *(float *)(*(int *)(in_ECX + 0x284) + 0x180);
    *(float *)(in_ECX + 0x1d4) =
         *(float *)(*(int *)(in_ECX + 0x284) + 0x184) * *(float *)(in_ECX + 0x1d4);
    sVar2 = *(short *)(in_ECX + 0x254);
    uVar9 = (int)sVar2 >> 0x1f;
    if (ABS(*(float *)(in_ECX + 0x274) - *(float *)(in_ECX + 0x10)) <=
        (float)(int)(((int)sVar2 ^ uVar9) - uVar9)) {
      if (sVar2 == 0) {
        local_18 = 0.0;
      }
      else {
        local_18 = (float)((uint)(0 < sVar2) * 2 + -1);
      }
      *(float *)(in_ECX + 0x1d4) =
           *(float *)(*(int *)(in_ECX + 0x284) + 0x188) * (float)(int)local_18 +
           *(float *)(in_ECX + 0x1d4);
    }
    else {
      *(undefined4 *)(in_ECX + 600) = 6;
    }
    break;
  case 6:
    *(float *)(in_ECX + 0x1d0) =
         *(float *)(*(int *)(in_ECX + 0x284) + 0x180) * *(float *)(in_ECX + 0x1d0);
    *(float *)(in_ECX + 0x1d4) =
         *(float *)(*(int *)(in_ECX + 0x284) + 0x184) * *(float *)(in_ECX + 0x1d4);
    if (*(short *)(in_ECX + 0x254) < 1) {
      if (*(float *)(in_ECX + 0x10) <= *(float *)(in_ECX + 0x274)) {
        *(float *)(in_ECX + 0x1d4) =
             *(float *)(in_ECX + 0x1d4) - *(float *)(*(int *)(in_ECX + 0x284) + 0x18c);
        break;
      }
    }
    else if (*(float *)(in_ECX + 0x274) <= *(float *)(in_ECX + 0x10)) {
      *(float *)(in_ECX + 0x1d4) =
           *(float *)(*(int *)(in_ECX + 0x284) + 0x18c) + *(float *)(in_ECX + 0x1d4);
      break;
    }
    *(undefined4 *)(in_ECX + 0x1d4) = 0;
    *(undefined1 *)(in_ECX + 0x26d) = 1;
    if (*(char *)(in_ECX + 0x237) == '\0') {
      cVar4 = FUN_00447b40();
      if (cVar4 == '\0') {
        FUN_004437a0();
        cVar4 = FUN_00447b20();
        if (cVar4 != '\0') {
          FUN_004436e0();
        }
      }
      else {
        FUN_00443740();
      }
    }
    else {
      FUN_004438a0();
    }
    break;
  case 7:
    cVar4 = FUN_00406230();
    if (cVar4 == '\0') {
      *(ushort *)(in_ECX + 0x30) = *(ushort *)(in_ECX + 0x30) & 0xfffe;
      FUN_00496eb0();
    }
  }
  iVar6 = *(int *)(in_ECX + 600);
  *(bool *)(in_ECX + 0x234) = iVar6 != 7;
  if ((*(char *)(*(int *)(in_ECX + 0x284) + 0x194) == '\0') &&
     ((*(char *)(*(int *)(in_ECX + 0x284) + 0x195) == '\0' || ((iVar6 != 5 && (iVar6 != 6)))))) {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  *(undefined1 *)(in_ECX + 0x233) = uVar5;
  FUN_00408640(in_ECX + 0x27c,0x3f800000);
  return;
}

