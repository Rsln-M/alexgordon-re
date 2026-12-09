// rea decompile_all
// name: FUN_00498000
// address: 0x498000
// body: available
// range: 0x498000-0x498713 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00498000(void)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  long lVar7;
  char *pcVar8;
  undefined4 *puVar9;
  int in_ECX;
  uint uVar10;
  double dVar11;
  
  uVar10 = 0;
  while ((*(int *)(in_ECX + 0x34) != 0 &&
         (uVar10 < (uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38)))) {
    if ((*(int *)(in_ECX + 0x34) == 0) ||
       ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
      FUN_005c393c();
    }
    iVar6 = uVar10 * 0x38;
    uVar2 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
    iVar3 = FUN_004283b0();
    if (((iVar3 == 0) && (10 < uVar2)) && (uVar2 == 0xb)) {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
        FUN_005c393c();
      }
      iVar3 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
      if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
        pcVar8 = (char *)(iVar3 + 4);
      }
      else {
        pcVar8 = *(char **)(iVar3 + 4);
      }
      pcVar4 = pcVar8;
      do {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
      } while (cVar1 != '\0');
      FUN_00403ad0(pcVar8,(int)pcVar4 - (int)(pcVar8 + 1));
      uVar5 = FUN_0048ac50();
      *(undefined4 *)(in_ECX + 0xdc) = uVar5;
      uVar10 = uVar10 + 1;
    }
    else {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
        FUN_005c393c();
      }
      uVar2 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
      iVar3 = FUN_004283b0();
      if (((iVar3 == 0) && (0xd < uVar2)) && (uVar2 == 0xe)) {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
          FUN_005c393c();
        }
        iVar3 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
        if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
          pcVar8 = (char *)(iVar3 + 4);
        }
        else {
          pcVar8 = *(char **)(iVar3 + 4);
        }
        pcVar4 = pcVar8;
        do {
          cVar1 = *pcVar4;
          pcVar4 = pcVar4 + 1;
        } while (cVar1 != '\0');
        FUN_00403ad0(pcVar8,(int)pcVar4 - (int)(pcVar8 + 1));
        uVar5 = FUN_0048ac50();
        *(undefined4 *)(in_ECX + 0xe0) = uVar5;
        uVar10 = uVar10 + 1;
      }
      else {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
          FUN_005c393c();
        }
        uVar2 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
        iVar3 = FUN_004283b0();
        if (((iVar3 == 0) && (0xe < uVar2)) && (uVar2 == 0xf)) {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
            FUN_005c393c();
          }
          iVar3 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
          if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
            dVar11 = _atof((char *)(iVar3 + 4));
            *(float *)(in_ECX + 0xe8) = (float)dVar11;
            uVar10 = uVar10 + 1;
          }
          else {
            dVar11 = _atof(*(char **)(iVar3 + 4));
            *(float *)(in_ECX + 0xe8) = (float)dVar11;
            uVar10 = uVar10 + 1;
          }
        }
        else {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
            FUN_005c393c();
          }
          uVar2 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
          iVar3 = FUN_004283b0();
          if (((iVar3 == 0) && (0xe < uVar2)) && (uVar2 == 0xf)) {
            if ((*(int *)(in_ECX + 0x34) == 0) ||
               ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
              FUN_005c393c();
            }
            iVar3 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
            if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
              dVar11 = _atof((char *)(iVar3 + 4));
              *(float *)(in_ECX + 0xec) = (float)dVar11;
              uVar10 = uVar10 + 1;
            }
            else {
              dVar11 = _atof(*(char **)(iVar3 + 4));
              *(float *)(in_ECX + 0xec) = (float)dVar11;
              uVar10 = uVar10 + 1;
            }
          }
          else {
            if ((*(int *)(in_ECX + 0x34) == 0) ||
               ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= uVar10)) {
              FUN_005c393c();
            }
            uVar2 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
            iVar6 = FUN_004283b0();
            if (((iVar6 == 0) && (0xb < uVar2)) && (uVar2 == 0xc)) {
              iVar6 = FUN_0048dfa0();
              if (*(uint *)(iVar6 + 0x34) < 0x10) {
                lVar7 = _atol((char *)(iVar6 + 0x20));
                *(long *)(in_ECX + 0xf0) = lVar7;
                uVar10 = uVar10 + 1;
              }
              else {
                lVar7 = _atol(*(char **)(iVar6 + 0x20));
                *(long *)(in_ECX + 0xf0) = lVar7;
                uVar10 = uVar10 + 1;
              }
            }
            else {
              iVar6 = FUN_0048dfa0();
              uVar2 = *(uint *)(iVar6 + 0x14);
              iVar6 = FUN_004283b0();
              if (((iVar6 == 0) && (0xe < uVar2)) && (uVar2 == 0xf)) {
                iVar6 = FUN_0048dfa0();
                if (*(uint *)(iVar6 + 0x34) < 0x10) {
                  pcVar8 = (char *)(iVar6 + 0x20);
                }
                else {
                  pcVar8 = *(char **)(iVar6 + 0x20);
                }
                _atol(pcVar8);
                puVar9 = (undefined4 *)FUN_004af550();
                *(undefined4 *)(in_ECX + 0xfc) = *puVar9;
                *(undefined4 *)(in_ECX + 0x100) = puVar9[1];
                *(undefined4 *)(in_ECX + 0x104) = puVar9[2];
                *(undefined4 *)(in_ECX + 0x108) = puVar9[3];
                uVar10 = uVar10 + 1;
              }
              else {
                iVar6 = FUN_0048dfa0();
                uVar2 = *(uint *)(iVar6 + 0x14);
                iVar6 = FUN_004283b0();
                if (((iVar6 == 0) && (0xd < uVar2)) && (uVar2 == 0xe)) {
                  iVar6 = FUN_0048dfa0();
                  if (*(uint *)(iVar6 + 0x34) < 0x10) {
                    lVar7 = _atol((char *)(iVar6 + 0x20));
                    *(long *)(in_ECX + 0x108) = lVar7;
                    uVar10 = uVar10 + 1;
                  }
                  else {
                    lVar7 = _atol(*(char **)(iVar6 + 0x20));
                    *(long *)(in_ECX + 0x108) = lVar7;
                    uVar10 = uVar10 + 1;
                  }
                }
                else {
                  iVar6 = FUN_0048dfa0();
                  uVar2 = *(uint *)(iVar6 + 0x14);
                  iVar6 = FUN_004283b0();
                  if (((iVar6 == 0) && (10 < uVar2)) && (uVar2 == 0xb)) {
                    iVar6 = FUN_0048dfa0();
                    if (*(uint *)(iVar6 + 0x34) < 0x10) {
                      pcVar8 = (char *)(iVar6 + 0x20);
                    }
                    else {
                      pcVar8 = *(char **)(iVar6 + 0x20);
                    }
                    dVar11 = _atof(pcVar8);
                    *(float *)(in_ECX + 0xf8) = ((float)dVar11 * 3.1415927) / 180.0;
                  }
                  uVar10 = uVar10 + 1;
                }
              }
            }
          }
        }
      }
    }
  }
  if ((*(int *)(in_ECX + 0xdc) != 0) && (*(int *)(in_ECX + 0x60) != 0)) {
    uVar5 = FUN_00497ea0();
    *(undefined4 *)(in_ECX + 0xe4) = uVar5;
  }
  *(undefined4 *)(in_ECX + 0xf4) = 0;
  return;
}

