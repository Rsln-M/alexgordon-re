// rea decompile_all
// name: FUN_004126b0
// address: 0x4126b0
// body: available
// range: 0x4126b0-0x412fc7 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004126b0(void)

{
  float fVar1;
  int *piVar2;
  char cVar3;
  int iVar4;
  int *in_ECX;
  uint uVar5;
  float10 fVar6;
  float fStack_10;
  float fStack_c;
  
  FUN_00401450();
  in_ECX[0x424] = 0;
  in_ECX[0x425] = 0;
  cVar3 = (**(code **)(**(int **)(in_ECX[0x1c] + 0x170) + 0x58))();
  if (cVar3 == '\0') {
    in_ECX[0x426] = 0;
    in_ECX[0x427] = 0;
  }
  else {
    in_ECX[0x426] = 1;
    in_ECX[0x427] = 1;
  }
  *(undefined1 *)(in_ECX + 0x158) = 0;
  in_ECX[0x14f] = in_ECX[0x74];
  piVar2 = in_ECX + 0x8a;
  in_ECX[0x150] = in_ECX[0x75];
  FUN_00411110();
  if ((char)*piVar2 == '\0') {
    cVar3 = '\0';
    if (*(short *)((int)in_ECX + 0x286) != 0) {
      cVar3 = (0 < *(short *)((int)in_ECX + 0x286)) * '\x02' + -1;
    }
    *(char *)piVar2 = cVar3;
    uVar5 = (int)*(short *)((int)in_ECX + 0x27e) >> 0x1f;
    if (0x77 < (int)(((int)*(short *)((int)in_ECX + 0x27e) ^ uVar5) - uVar5)) goto LAB_00412796;
    uVar5 = (int)(short)in_ECX[0x9f] >> 0x1f;
    iVar4 = ((int)(short)in_ECX[0x9f] ^ uVar5) - uVar5;
    if (*(char *)((int)in_ECX + 0x553) == '\0') {
      *(bool *)((int)in_ECX + 0x553) = 0x8c < iVar4;
    }
    else {
      *(bool *)((int)in_ECX + 0x553) = 100 < iVar4;
    }
  }
  else {
LAB_00412796:
    *(undefined1 *)((int)in_ECX + 0x553) = 1;
  }
  if ((*(char *)((int)in_ECX + 0x28e) == '\0') && ((char)in_ECX[0x8c] != '\0')) {
    *(undefined1 *)((int)in_ECX + 0x553) = 0;
  }
  if ((*(char *)((int)in_ECX + 0x54a) != '\0') && (*(char *)((int)in_ECX + 0x54b) == '\0')) {
    *(undefined1 *)((int)in_ECX + 0x553) = 0;
  }
  if (0 < in_ECX[0x3b6]) {
    in_ECX[0x3b6] = in_ECX[0x3b6] + -1;
  }
  if (in_ECX[0x3b7] < -4) {
    in_ECX[0x3b7] = 5;
  }
  else {
    in_ECX[0x3b7] = in_ECX[0x3b7] + -1;
  }
  if (in_ECX[0x3b8] != 0) {
    FUN_00414420();
    in_ECX[0x74] = (int)((float)in_ECX[0x74] * 0.9);
    in_ECX[0x75] = (int)((float)in_ECX[0x75] * 0.9);
    in_ECX[0x3b9] = in_ECX[0x3b9] + 1;
    if (((*(byte *)(in_ECX[0x1c] + 0x178) & 2) == 0) ||
       (((*(byte *)(in_ECX[0x1c] + 0x178) & 1) != 0 &&
        ((float)in_ECX[0x71] + (float)in_ECX[4] <= 0.0)))) {
      in_ECX[0x75] = (int)((float)in_ECX[0x75] + 0.6);
    }
    if (in_ECX[0x3b9] < 0x97) {
      return;
    }
    in_ECX[0x3b8] = 0;
    return;
  }
  if ((((in_ECX[0x3bd] != 0) && ((char)in_ECX[0x3bc] != '\0')) &&
      (*(char *)((int)in_ECX + 0x54d) != '\0')) &&
     (*(short *)(*(int *)(in_ECX[0x3bd] + 0x2c) + 4) == 0x455)) {
LAB_00412c23:
    if (*(char *)((int)in_ECX + 0x552) == '\0') {
      cVar3 = FUN_0041fae0();
      if (cVar3 == '\0') {
        cVar3 = FUN_0041faa0();
        if (cVar3 == '\0') {
          cVar3 = FUN_0041fa70();
          if (cVar3 == '\0') {
            if (*(char *)((int)in_ECX + 0x556) == '\0') {
              FUN_004131d0();
              cVar3 = FUN_0041ce90();
              if ((cVar3 == '\0') || (in_ECX[0x15d] != 0)) {
                if ((*(char *)((int)in_ECX + 0x549) != '\0') &&
                   ((((*(char *)((int)in_ECX + 0x28e) == '\0' && ((char)in_ECX[0x8b] != '\0')) ||
                     (((float)in_ECX[0x150] < 0.0 &&
                      (fVar1 = (float)in_ECX[0x75], !NAN(fVar1) && 0.0 < fVar1 != (fVar1 == 0.0)))))
                    && (cVar3 = FUN_0041ced0(), cVar3 != '\0')))) {
                  FUN_0041d1e0();
                }
              }
              else {
                FUN_0041c010();
              }
            }
            else {
              FUN_004141c0();
            }
          }
          else {
            FUN_0041f1e0();
          }
        }
        else {
          FUN_0041f180();
        }
      }
      else {
        in_ECX[0x3bf] = in_ECX[0x3bd];
        cVar3 = FUN_0041e010();
        if (cVar3 == '\0') {
          *(ushort *)(in_ECX + 0x86) = *(ushort *)(in_ECX + 0x86) | 0x40;
          *(undefined1 *)((int)in_ECX + 0x54d) = 0;
          *(undefined1 *)(in_ECX + 0x3bc) = 0;
          in_ECX[0x3bd] = 0;
          *(undefined1 *)(in_ECX + 0x3c1) = 1;
        }
      }
    }
    else {
      FUN_00413900(in_ECX);
    }
    if ((((*(byte *)(in_ECX[0x1c] + 0x178) & 4) != 0) &&
        (-1.0 < (float)in_ECX[0x71] + (float)in_ECX[4] + (float)in_ECX[0x73])) &&
       (cVar3 = (**(code **)(**(int **)(in_ECX[0x1c] + 0x170) + 0x14))(), cVar3 == '\0')) {
      fStack_10 = 0.0;
      fStack_c = 0.0;
      (**(code **)(*in_ECX + 0x94))(0xbe800000);
    }
    fStack_10 = (float)in_ECX[0x74] * (float)in_ECX[0x74] +
                (float)in_ECX[0x75] * (float)in_ECX[0x75];
    fVar6 = (float10)FUN_00403e30(fStack_10);
    fStack_10 = (float)fVar6;
    if (50.0 < fStack_10) {
      in_ECX[0x74] = (int)(((float)in_ECX[0x74] * 50.0) / fStack_10);
      in_ECX[0x75] = (int)(((float)in_ECX[0x75] * 50.0) / fStack_10);
    }
    cVar3 = FUN_0041d8b0();
    if (cVar3 != '\0') {
      cVar3 = FUN_0041dc70(&fStack_10);
      if (cVar3 == '\0') {
        FUN_0041ded0();
      }
      else {
        FUN_0041ef40();
      }
      in_ECX[0x74] = (int)fStack_10;
      in_ECX[0x75] = (int)fStack_c;
      in_ECX[0x74] = (int)((float)in_ECX[0x74] - (float)in_ECX[3]);
      in_ECX[0x75] = (int)((float)in_ECX[0x75] - (float)in_ECX[4]);
      *(undefined1 *)(in_ECX + 0x3bc) = 1;
    }
    cVar3 = FUN_0041eff0();
    if (cVar3 != '\0') {
      (**(code **)(*in_ECX + 0x70))(&fStack_10);
      in_ECX[0x74] = *(int *)(in_ECX[0x3bd] + 0xc);
      in_ECX[0x75] = *(int *)(in_ECX[0x3bd] + 0x10);
      in_ECX[0x74] = (int)((float)in_ECX[0x74] - fStack_10);
      in_ECX[0x75] = (int)((float)in_ECX[0x75] - fStack_c);
      *(undefined1 *)(in_ECX + 0x3bc) = 1;
    }
    if ((char)in_ECX[0x3bc] == '\0') {
      in_ECX[0x3bd] = 0;
    }
    in_ECX[0x3c0] = 0;
    if (*(char *)((int)in_ECX + 0x28e) == '\0') {
      cVar3 = (char)*piVar2;
    }
    else {
      cVar3 = '\0';
    }
    *(char *)(in_ECX + 0x14e) = cVar3;
    iVar4 = in_ECX[0x3bd];
    *(undefined1 *)(in_ECX + 0x3b5) = 0;
    if (((iVar4 == 0) || ((char)in_ECX[0x3bc] == '\0')) ||
       ((*(char *)((int)in_ECX + 0x54d) == '\0' ||
        ((*(short *)(*(int *)(iVar4 + 0x2c) + 4) != 0x44e || (*(short *)(iVar4 + 0x224) == 0)))))) {
      if ((char)in_ECX[0x7a] == '\n') {
        if (in_ECX[0x14d] == 1) {
          fVar1 = (float)in_ECX[9] + 8.0;
        }
        else {
          fVar1 = (float)in_ECX[9] - 8.0;
        }
      }
      else {
        fVar1 = 0.0;
      }
      in_ECX[9] = (int)fVar1;
    }
    if (((*(byte *)(in_ECX[0x1c] + 0x178) & 2) != 0) &&
       (((*(byte *)(in_ECX[0x1c] + 0x178) & 1) == 0 ||
        (0.0 < (float)in_ECX[0x71] + (float)in_ECX[4] + (float)in_ECX[0x73])))) {
      if (100U - in_ECX[0x3b0] < 0x32) {
        FUN_0041ca10();
      }
      else {
        fStack_10 = ABS((float)in_ECX[0x74]);
        if (fStack_10 <= 0.1) {
          FUN_0041cd90();
        }
        else {
          FUN_0041cb70();
        }
      }
    }
    if ((*(char *)((int)in_ECX + 0x54f) != '\0') && ((char)in_ECX[0x154] == '\0')) {
      FUN_0041c840();
    }
    if (in_ECX[0x421] < 1) {
      return;
    }
    in_ECX[0x421] = in_ECX[0x421] + -1;
    return;
  }
  if (in_ECX[0x3bb] != 0) {
    in_ECX[0x426] = 1;
    in_ECX[0x427] = 1;
    FUN_00414420();
    in_ECX[0x74] = (int)((float)in_ECX[0x74] * 0.9);
    in_ECX[0x75] = (int)((float)in_ECX[0x75] * 0.9);
    iVar4 = in_ECX[0x3bb];
    in_ECX[0x75] = (int)((float)in_ECX[0x75] + 0.6);
    if (iVar4 == 1) {
      if (*(char *)((int)in_ECX + 0x549) != '\0') {
        return;
      }
      cVar3 = FUN_00410940();
      if ((cVar3 == '\0') && (cVar3 = FUN_00410920(), cVar3 == '\0')) {
        FUN_0040e840(in_ECX,1,0);
        return;
      }
      in_ECX[0x3bb] = 2;
      FUN_0040e840(in_ECX,0,0);
      FUN_004086f0("HERO_WIN",0x3f800000);
      return;
    }
    if (iVar4 == 2) {
      if (in_ECX[0x80] == in_ECX[0x81]) {
        return;
      }
      FUN_0040e840(in_ECX,1,0);
      in_ECX[0x3bb] = 3;
      in_ECX[0x3b9] = 0;
      FUN_0041f3b0();
      return;
    }
    if (iVar4 != 3) {
      return;
    }
    if (in_ECX[0x3b9] < 0x96) {
      in_ECX[0x3b9] = in_ECX[0x3b9] + 1;
      return;
    }
    in_ECX[0x3bb] = 4;
    piVar2 = *(int **)(in_ECX[0x1c] + 0x170);
    cVar3 = FUN_00410920();
    if (cVar3 != '\0') {
      (**(code **)(*piVar2 + 0x34))();
      return;
    }
    cVar3 = FUN_00410940();
    if (cVar3 == '\0') {
      return;
    }
    (**(code **)(*piVar2 + 0x28))();
    return;
  }
  iVar4 = *(int *)(in_ECX[0x1c] + 0x170);
  if ((*(char *)(*(int *)(iVar4 + 8) + 0x179) != '\0') &&
     (*(int *)(iVar4 + 0x88) <= *(int *)(iVar4 + 0x84))) {
    in_ECX[0x3bb] = 1;
    FUN_00410000(0x3f800000);
    FUN_00410140(0x3f800000);
  }
  if ((in_ECX[0x3ba] == 0) || (cVar3 = FUN_0041fae0(), cVar3 != '\0')) {
    iVar4 = *(int *)(in_ECX[0x1c] + 0x170);
    uVar5 = (uint)*(ushort *)(*(int *)(iVar4 + 8) + 0x17a) * 1000;
    if ((uVar5 != 0) && (uVar5 < *(uint *)(iVar4 + 4))) {
      in_ECX[0x3ba] = 3;
      (**(code **)(**(int **)(in_ECX[0x1c] + 0x170) + 0x30))();
      FUN_00410000(0x3f800000);
      FUN_00410140(0x3f800000);
    }
    goto LAB_00412c23;
  }
  in_ECX[0x426] = 1;
  in_ECX[0x427] = 1;
  FUN_00414420();
  in_ECX[0x74] = (int)((float)in_ECX[0x74] * 0.9);
  in_ECX[0x75] = (int)((float)in_ECX[0x75] * 0.9);
  in_ECX[0x75] = (int)((float)in_ECX[0x75] + 0.6);
  if ((in_ECX[0x3ba] == 3) || (in_ECX[0x3ba] == 4)) {
    if (*(char *)((int)in_ECX + 0x549) == '\0') {
      FUN_0040e840(in_ECX,1,0);
      return;
    }
    FUN_0040e840(in_ECX,0,0);
    return;
  }
  if (*(char *)((int)in_ECX + 0x549) == '\0') {
    if ((char)in_ECX[0x7a] == '\x16') goto LAB_00412b4a;
    FUN_0040e840(in_ECX,0,0);
    FUN_004086f0("HERO_DEATH",0x3f800000);
  }
  if ((char)in_ECX[0x7a] != '\x16') {
    return;
  }
LAB_00412b4a:
  if ((in_ECX[0x80] == in_ECX[0x81]) || (in_ECX[0x3ba] == 2)) {
    return;
  }
  in_ECX[0x3ba] = 2;
  piVar2 = *(int **)(in_ECX[0x1c] + 0x170);
  if (*(char *)((int)piVar2 + 0x1419) == '\0') {
    (**(code **)(*piVar2 + 8))(piVar2[0x1a] + -1,0);
    return;
  }
  (**(code **)(*piVar2 + 0x24))();
  return;
}

