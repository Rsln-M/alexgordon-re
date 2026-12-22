// rea decompile_all
// name: FUN_00498be0
// address: 0x498be0
// body: available
// range: 0x498be0-0x49ad2f inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00498be0(void)

{
  ushort *puVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  uint uVar9;
  long lVar10;
  int in_ECX;
  double dVar11;
  uint local_100;
  int local_f8;
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  float local_a8;
  float local_a4;
  int local_88;
  float local_7c;
  float local_74;
  float local_6c;
  float local_60;
  float local_54;
  float local_50;
  float local_4c;
  
  local_4c = 0.0;
  local_60 = 0.0;
  local_54 = 0.0;
  local_50 = 0.0;
  local_88 = 0;
  local_e8 = 1.0;
  local_d0 = 1.0;
  local_b8 = 1.0;
  local_100 = 0;
  local_e4 = 0.0;
  local_cc = 0.0;
  local_b4 = 0.0;
  local_7c = 0.0;
  local_74 = 0.0;
  local_6c = 0.0;
  local_ec = 0.0;
  local_f0 = 0.0;
  fVar2 = (float)*(int *)(in_ECX + 100);
  fVar3 = (float)*(int *)(in_ECX + 0x68);
  fVar4 = (float)*(int *)(in_ECX + 0x6c);
  fVar5 = (float)*(int *)(in_ECX + 0x70);
  local_c8 = fVar2;
  local_c4 = fVar3;
  local_c0 = fVar4;
  local_bc = fVar5;
  local_b0 = fVar2;
  local_ac = fVar3;
  local_a8 = fVar4;
  local_a4 = fVar5;
LAB_00498d28:
  do {
    while( true ) {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
        puVar1 = (ushort *)(in_ECX + 0xfc);
        FUN_00432cc0();
        if ((local_d0 != local_e8) || ((local_b8 != local_d0 || (local_b8 != 1.0)))) {
          *puVar1 = *puVar1 | 4;
          *(float *)(in_ECX + 0x11c) = local_e8;
          *(float *)(in_ECX + 0x134) = local_d0;
          *(float *)(in_ECX + 0x14c) = local_b8;
        }
        if (((local_cc != local_e4) || (local_b4 != local_cc)) || (local_b4 != 0.0)) {
          *puVar1 = *puVar1 | 8;
          *(float *)(in_ECX + 0x120) = local_e4;
          *(float *)(in_ECX + 0x138) = local_cc;
          *(float *)(in_ECX + 0x150) = local_b4;
        }
        if (((local_c8 != fVar2) || (local_b0 != local_c8)) || (local_b0 != 255.0)) {
          *puVar1 = *puVar1 | 0x10;
          *(float *)(in_ECX + 0x124) = fVar2;
          *(float *)(in_ECX + 0x13c) = local_c8;
          *(float *)(in_ECX + 0x154) = local_b0;
        }
        if (((local_c4 != fVar3) || (local_ac != local_c4)) || (local_ac != 255.0)) {
          *puVar1 = *puVar1 | 0x10;
          *(float *)(in_ECX + 0x128) = fVar3;
          *(float *)(in_ECX + 0x140) = local_c4;
          *(float *)(in_ECX + 0x158) = local_ac;
        }
        if (((local_c0 != fVar4) || (local_a8 != local_c0)) || (local_a8 != 255.0)) {
          *puVar1 = *puVar1 | 0x10;
          *(float *)(in_ECX + 300) = fVar4;
          *(float *)(in_ECX + 0x144) = local_c0;
          *(float *)(in_ECX + 0x15c) = local_a8;
        }
        if (((local_bc != fVar5) || (local_a4 != local_bc)) || (local_a4 != 255.0)) {
          *puVar1 = *puVar1 | 0x10;
          *(float *)(in_ECX + 0x130) = fVar5;
          *(float *)(in_ECX + 0x148) = local_bc;
          *(float *)(in_ECX + 0x160) = local_a4;
        }
        if (local_4c != 0.0) {
          *puVar1 = *puVar1 | 0x40;
          *(float *)(in_ECX + 0x168) = local_4c;
        }
        if (local_88 != 0) {
          *puVar1 = *puVar1 | 0x80;
          *(float *)(in_ECX + 0x170) = local_60;
          *(int *)(in_ECX + 0x16c) = local_88;
        }
        if ((local_54 != 0.0) || (local_50 != 0.0)) {
          *(float *)(in_ECX + 0x114) = local_54;
          *(float *)(in_ECX + 0x118) = local_50;
          *puVar1 = *puVar1 | 0x200;
        }
        if (((local_f8 != 0) && (local_f8 != 1)) && (local_f8 != 5)) {
          FUN_0041f980();
        }
        FUN_00432100();
        *(float *)(in_ECX + 0x24c) = local_7c;
        *(float *)(in_ECX + 0x250) = local_74;
        *(float *)(in_ECX + 0x254) = local_6c;
        *(float *)(in_ECX + 0x270) = local_ec;
        *(float *)(in_ECX + 0x274) = local_f0;
        *(undefined4 *)(in_ECX + 0xf8) = 0;
        FUN_00403990(in_ECX + 0xdc,0,0xffffffff);
        iVar7 = FUN_0048db00();
        if (iVar7 == 0) {
          *(undefined4 *)(in_ECX + 0x234) = *(undefined4 *)(in_ECX + 0xf8);
          return;
        }
        iVar7 = FUN_005c4c78();
        if (iVar7 == 0) {
          *(undefined4 *)(in_ECX + 0x234) = *(undefined4 *)(in_ECX + 0xf8);
          return;
        }
        *(int *)(in_ECX + 0xf8) = iVar7 + 0xdc;
        *(int *)(in_ECX + 0x234) = iVar7 + 0xdc;
        return;
      }
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
        FUN_005c393c();
      }
      iVar7 = *(int *)(in_ECX + 0x34);
      iVar6 = local_100 * 0x38;
      if (*(int *)(iVar6 + 0x30 + iVar7) != 0) break;
LAB_0049a737:
      local_100 = local_100 + 1;
    }
    if ((iVar7 == 0) || ((uint)((*(int *)(in_ECX + 0x38) - iVar7) / 0x38) <= local_100)) {
      FUN_005c393c();
    }
    uVar9 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
    iVar7 = FUN_004283b0();
    if (((iVar7 != 0) || (uVar9 < 0xd)) || (uVar9 != 0xd)) {
      if ((*(int *)(in_ECX + 0x34) == 0) ||
         ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
        FUN_005c393c();
      }
      uVar9 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
      iVar7 = FUN_004283b0();
      if (((iVar7 == 0) && (0xf < uVar9)) && (uVar9 == 0x10)) {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
          FUN_005c393c();
        }
        iVar7 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
        if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
          dVar11 = _atof((char *)(iVar7 + 4));
          local_e8 = (float)dVar11;
          local_100 = local_100 + 1;
        }
        else {
          dVar11 = _atof(*(char **)(iVar7 + 4));
          local_e8 = (float)dVar11;
          local_100 = local_100 + 1;
        }
      }
      else {
        if ((*(int *)(in_ECX + 0x34) == 0) ||
           ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
          FUN_005c393c();
        }
        uVar9 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
        iVar7 = FUN_004283b0();
        if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
            FUN_005c393c();
          }
          iVar7 = iVar6 + 0x1c + *(int *)(in_ECX + 0x34);
          if (*(uint *)(iVar6 + 0x34 + *(int *)(in_ECX + 0x34)) < 0x10) {
            pcVar8 = (char *)(iVar7 + 4);
          }
          else {
            pcVar8 = *(char **)(iVar7 + 4);
          }
          dVar11 = _atof(pcVar8);
          local_100 = local_100 + 1;
          local_e4 = (float)(((float10)dVar11 * (float10)3.1415927410125732) / (float10)180.0);
        }
        else {
          if ((*(int *)(in_ECX + 0x34) == 0) ||
             ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
            FUN_005c393c();
          }
          uVar9 = *(uint *)(*(int *)(in_ECX + 0x34) + 0x14 + iVar6);
          iVar7 = FUN_004283b0();
          if (((iVar7 == 0) && (0xf < uVar9)) && (uVar9 == 0x10)) {
            iVar7 = FUN_0048dfa0();
            if (*(uint *)(iVar7 + 0x34) < 0x10) {
              pcVar8 = (char *)(iVar7 + 0x20);
            }
            else {
              pcVar8 = *(char **)(iVar7 + 0x20);
            }
            uVar9 = _atol(pcVar8);
            local_100 = local_100 + 1;
            local_c8 = (float)(uVar9 & 0xff);
            local_c4 = (float)((int)uVar9 >> 8 & 0xff);
            local_c0 = (float)((int)uVar9 >> 0x10 & 0xff);
          }
          else {
            iVar7 = FUN_0048dfa0();
            uVar9 = *(uint *)(iVar7 + 0x14);
            iVar7 = FUN_004283b0();
            if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
              iVar7 = FUN_0048dfa0();
              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                pcVar8 = (char *)(iVar7 + 0x20);
              }
              else {
                pcVar8 = *(char **)(iVar7 + 0x20);
              }
              lVar10 = _atol(pcVar8);
              local_100 = local_100 + 1;
              local_bc = (float)lVar10;
            }
            else {
              iVar7 = FUN_0048dfa0();
              uVar9 = *(uint *)(iVar7 + 0x14);
              iVar7 = FUN_004283b0();
              if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
                iVar7 = FUN_0048dfa0();
                if (*(uint *)(iVar7 + 0x34) < 0x10) {
                  dVar11 = _atof((char *)(iVar7 + 0x20));
                  local_d0 = (float)dVar11;
                  local_100 = local_100 + 1;
                }
                else {
                  dVar11 = _atof(*(char **)(iVar7 + 0x20));
                  local_d0 = (float)dVar11;
                  local_100 = local_100 + 1;
                }
              }
              else {
                iVar7 = FUN_0048dfa0();
                uVar9 = *(uint *)(iVar7 + 0x14);
                iVar7 = FUN_004283b0();
                if (((iVar7 == 0) && (0x11 < uVar9)) && (uVar9 == 0x12)) {
                  iVar7 = FUN_0048dfa0();
                  if (*(uint *)(iVar7 + 0x34) < 0x10) {
                    pcVar8 = (char *)(iVar7 + 0x20);
                  }
                  else {
                    pcVar8 = *(char **)(iVar7 + 0x20);
                  }
                  dVar11 = _atof(pcVar8);
                  local_100 = local_100 + 1;
                  local_cc = (float)(((float10)dVar11 * (float10)3.1415927410125732) /
                                    (float10)180.0);
                }
                else {
                  iVar7 = FUN_0048dfa0();
                  uVar9 = *(uint *)(iVar7 + 0x14);
                  iVar7 = FUN_004283b0();
                  if (((iVar7 == 0) && (0xf < uVar9)) && (uVar9 == 0x10)) {
                    iVar7 = FUN_0048dfa0();
                    if (*(uint *)(iVar7 + 0x34) < 0x10) {
                      pcVar8 = (char *)(iVar7 + 0x20);
                    }
                    else {
                      pcVar8 = *(char **)(iVar7 + 0x20);
                    }
                    uVar9 = _atol(pcVar8);
                    local_100 = local_100 + 1;
                    local_b0 = (float)(uVar9 & 0xff);
                    local_ac = (float)((int)uVar9 >> 8 & 0xff);
                    local_a8 = (float)((int)uVar9 >> 0x10 & 0xff);
                  }
                  else {
                    iVar7 = FUN_0048dfa0();
                    uVar9 = *(uint *)(iVar7 + 0x14);
                    iVar7 = FUN_004283b0();
                    if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
                      iVar7 = FUN_0048dfa0();
                      if (*(uint *)(iVar7 + 0x34) < 0x10) {
                        pcVar8 = (char *)(iVar7 + 0x20);
                      }
                      else {
                        pcVar8 = *(char **)(iVar7 + 0x20);
                      }
                      lVar10 = _atol(pcVar8);
                      local_100 = local_100 + 1;
                      local_a4 = (float)lVar10;
                    }
                    else {
                      iVar7 = FUN_0048dfa0();
                      uVar9 = *(uint *)(iVar7 + 0x14);
                      iVar7 = FUN_004283b0();
                      if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
                        iVar7 = FUN_0048dfa0();
                        if (*(uint *)(iVar7 + 0x34) < 0x10) {
                          dVar11 = _atof((char *)(iVar7 + 0x20));
                          local_b8 = (float)dVar11;
                          local_100 = local_100 + 1;
                        }
                        else {
                          dVar11 = _atof(*(char **)(iVar7 + 0x20));
                          local_b8 = (float)dVar11;
                          local_100 = local_100 + 1;
                        }
                      }
                      else {
                        iVar7 = FUN_0048dfa0();
                        uVar9 = *(uint *)(iVar7 + 0x14);
                        iVar7 = FUN_004283b0();
                        if (((iVar7 == 0) && (0x11 < uVar9)) && (uVar9 == 0x12)) {
                          iVar7 = FUN_0048dfa0();
                          if (*(uint *)(iVar7 + 0x34) < 0x10) {
                            pcVar8 = (char *)(iVar7 + 0x20);
                          }
                          else {
                            pcVar8 = *(char **)(iVar7 + 0x20);
                          }
                          dVar11 = _atof(pcVar8);
                          local_100 = local_100 + 1;
                          local_b4 = (float)(((float10)dVar11 * (float10)3.1415927410125732) /
                                            (float10)180.0);
                        }
                        else {
                          iVar7 = FUN_0048dfa0();
                          uVar9 = *(uint *)(iVar7 + 0x14);
                          iVar7 = FUN_004283b0();
                          if (((iVar7 == 0) && (6 < uVar9)) && (uVar9 == 7)) {
                            iVar7 = FUN_0048dfa0();
                            if (*(uint *)(iVar7 + 0x34) < 0x10) {
                              _atol((char *)(iVar7 + 0x20));
                              local_100 = local_100 + 1;
                            }
                            else {
                              _atol(*(char **)(iVar7 + 0x20));
                              local_100 = local_100 + 1;
                            }
                          }
                          else {
                            iVar7 = FUN_0048dfa0();
                            uVar9 = *(uint *)(iVar7 + 0x14);
                            iVar7 = FUN_004283b0();
                            if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
                              iVar7 = FUN_0048dfa0();
                              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                _atol((char *)(iVar7 + 0x20));
                                local_100 = local_100 + 1;
                              }
                              else {
                                _atol(*(char **)(iVar7 + 0x20));
                                local_100 = local_100 + 1;
                              }
                            }
                            else {
                              iVar7 = FUN_0048dfa0();
                              uVar9 = *(uint *)(iVar7 + 0x14);
                              iVar7 = FUN_004283b0();
                              if (((iVar7 == 0) && (9 < uVar9)) && (uVar9 == 10)) {
                                iVar7 = FUN_0048dfa0();
                                if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                  _atof((char *)(iVar7 + 0x20));
                                  local_100 = local_100 + 1;
                                }
                                else {
                                  _atof(*(char **)(iVar7 + 0x20));
                                  local_100 = local_100 + 1;
                                }
                              }
                              else {
                                iVar7 = FUN_0048dfa0();
                                uVar9 = *(uint *)(iVar7 + 0x14);
                                iVar7 = FUN_004283b0();
                                if (((iVar7 == 0) && (10 < uVar9)) && (uVar9 == 0xb)) {
                                  iVar7 = FUN_0048dfa0();
                                  if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                    _atol((char *)(iVar7 + 0x20));
                                    local_100 = local_100 + 1;
                                  }
                                  else {
                                    _atol(*(char **)(iVar7 + 0x20));
                                    local_100 = local_100 + 1;
                                  }
                                }
                                else {
                                  iVar7 = FUN_0048dfa0();
                                  uVar9 = *(uint *)(iVar7 + 0x14);
                                  iVar7 = FUN_004283b0();
                                  if (((iVar7 == 0) && (0xc < uVar9)) && (uVar9 == 0xd)) {
                                    iVar7 = FUN_0048dfa0();
                                    if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                      _atol((char *)(iVar7 + 0x20));
                                      local_100 = local_100 + 1;
                                    }
                                    else {
                                      _atol(*(char **)(iVar7 + 0x20));
                                      local_100 = local_100 + 1;
                                    }
                                  }
                                  else {
                                    iVar7 = FUN_0048dfa0();
                                    uVar9 = *(uint *)(iVar7 + 0x14);
                                    iVar7 = FUN_004283b0();
                                    if (((iVar7 == 0) && (9 < uVar9)) && (uVar9 == 10)) {
                                      iVar7 = FUN_0048dfa0();
                                      if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                        _atof((char *)(iVar7 + 0x20));
                                        local_100 = local_100 + 1;
                                      }
                                      else {
                                        _atof(*(char **)(iVar7 + 0x20));
                                        local_100 = local_100 + 1;
                                      }
                                    }
                                    else {
                                      iVar7 = FUN_0048dfa0();
                                      uVar9 = *(uint *)(iVar7 + 0x14);
                                      iVar7 = FUN_004283b0();
                                      if (((iVar7 == 0) && (0x10 < uVar9)) && (uVar9 == 0x11)) {
                                        iVar7 = FUN_0048dfa0();
                                        if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                          _atof((char *)(iVar7 + 0x20));
                                          local_100 = local_100 + 1;
                                        }
                                        else {
                                          _atof(*(char **)(iVar7 + 0x20));
                                          local_100 = local_100 + 1;
                                        }
                                      }
                                      else {
                                        iVar7 = FUN_0048dfa0();
                                        uVar9 = *(uint *)(iVar7 + 0x14);
                                        iVar7 = FUN_004283b0();
                                        if (((iVar7 == 0) && (10 < uVar9)) && (uVar9 == 0xb)) {
                                          iVar7 = FUN_0048dfa0();
                                          if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                            local_f8 = _atol((char *)(iVar7 + 0x20));
                                            local_100 = local_100 + 1;
                                          }
                                          else {
                                            local_f8 = _atol(*(char **)(iVar7 + 0x20));
                                            local_100 = local_100 + 1;
                                          }
                                        }
                                        else {
                                          iVar7 = FUN_0048dfa0();
                                          uVar9 = *(uint *)(iVar7 + 0x14);
                                          iVar7 = FUN_004283b0();
                                          if (((iVar7 == 0) && (0xf < uVar9)) && (uVar9 == 0x10)) {
                                            iVar7 = FUN_0048dfa0();
                                            if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                              _atof((char *)(iVar7 + 0x20));
                                              local_100 = local_100 + 1;
                                            }
                                            else {
                                              _atof(*(char **)(iVar7 + 0x20));
                                              local_100 = local_100 + 1;
                                            }
                                          }
                                          else {
                                            iVar7 = FUN_0048dfa0();
                                            uVar9 = *(uint *)(iVar7 + 0x14);
                                            iVar7 = FUN_004283b0();
                                            if (((iVar7 == 0) && (9 < uVar9)) && (uVar9 == 10)) {
                                              iVar7 = FUN_0048dfa0();
                                              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                _atof((char *)(iVar7 + 0x20));
                                                local_100 = local_100 + 1;
                                              }
                                              else {
                                                _atof(*(char **)(iVar7 + 0x20));
                                                local_100 = local_100 + 1;
                                              }
                                            }
                                            else {
                                              iVar7 = FUN_0048dfa0();
                                              uVar9 = *(uint *)(iVar7 + 0x14);
                                              iVar7 = FUN_004283b0();
                                              if (((iVar7 == 0) && (9 < uVar9)) && (uVar9 == 10)) {
                                                iVar7 = FUN_0048dfa0();
                                                if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                  _atof((char *)(iVar7 + 0x20));
                                                  local_100 = local_100 + 1;
                                                }
                                                else {
                                                  _atof(*(char **)(iVar7 + 0x20));
                                                  local_100 = local_100 + 1;
                                                }
                                              }
                                              else {
                                                iVar7 = FUN_0048dfa0();
                                                uVar9 = *(uint *)(iVar7 + 0x14);
                                                iVar7 = FUN_004283b0();
                                                if (((iVar7 == 0) && (0xf < uVar9)) &&
                                                   (uVar9 == 0x10)) {
                                                  iVar7 = FUN_0048dfa0();
                                                  if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                    _atof((char *)(iVar7 + 0x20));
                                                    local_100 = local_100 + 1;
                                                  }
                                                  else {
                                                    _atof(*(char **)(iVar7 + 0x20));
                                                    local_100 = local_100 + 1;
                                                  }
                                                }
                                                else {
                                                  iVar7 = FUN_0048dfa0();
                                                  uVar9 = *(uint *)(iVar7 + 0x14);
                                                  iVar7 = FUN_004283b0();
                                                  if (((iVar7 == 0) && (0xf < uVar9)) &&
                                                     (uVar9 == 0x10)) {
                                                    iVar7 = FUN_0048dfa0();
                                                    if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                      _atof((char *)(iVar7 + 0x20));
                                                      local_100 = local_100 + 1;
                                                    }
                                                    else {
                                                      _atof(*(char **)(iVar7 + 0x20));
                                                      local_100 = local_100 + 1;
                                                    }
                                                  }
                                                  else {
                                                    iVar7 = FUN_0048dfa0();
                                                    uVar9 = *(uint *)(iVar7 + 0x14);
                                                    iVar7 = FUN_004283b0();
                                                    if (((iVar7 == 0) && (0xd < uVar9)) &&
                                                       (uVar9 == 0xe)) {
                                                      iVar7 = FUN_0048dfa0();
                                                      if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                        _atof((char *)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                      else {
                                                        _atof(*(char **)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                    }
                                                    else {
                                                      iVar7 = FUN_0048dfa0();
                                                      uVar9 = *(uint *)(iVar7 + 0x14);
                                                      iVar7 = FUN_004283b0();
                                                      if (((iVar7 == 0) && (9 < uVar9)) &&
                                                         (uVar9 == 10)) {
                                                        iVar7 = FUN_0048dfa0();
                                                        if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                          _atol((char *)(iVar7 + 0x20));
                                                          local_100 = local_100 + 1;
                                                        }
                                                        else {
                                                          _atol(*(char **)(iVar7 + 0x20));
                                                          local_100 = local_100 + 1;
                                                        }
                                                      }
                                                      else {
                                                        iVar7 = FUN_0048dfa0();
                                                        uVar9 = *(uint *)(iVar7 + 0x14);
                                                        iVar7 = FUN_004283b0();
                                                        if (((iVar7 == 0) && (0xb < uVar9)) &&
                                                           (uVar9 == 0xc)) {
                                                          iVar7 = FUN_0048dfa0();
                                                          if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                            _atof((char *)(iVar7 + 0x20));
                                                            local_100 = local_100 + 1;
                                                          }
                                                          else {
                                                            _atof(*(char **)(iVar7 + 0x20));
                                                            local_100 = local_100 + 1;
                                                          }
                                                        }
                                                        else {
                                                          iVar7 = FUN_0048dfa0();
                                                          uVar9 = *(uint *)(iVar7 + 0x14);
                                                          iVar7 = FUN_004283b0();
                                                          if (((iVar7 == 0) && (0xb < uVar9)) &&
                                                             (uVar9 == 0xc)) {
                                                            iVar7 = FUN_0048dfa0();
                                                            if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                              _atof((char *)(iVar7 + 0x20));
                                                              local_100 = local_100 + 1;
                                                            }
                                                            else {
                                                              _atof(*(char **)(iVar7 + 0x20));
                                                              local_100 = local_100 + 1;
                                                            }
                                                          }
                                                          else {
                                                            iVar7 = FUN_0048dfa0();
                                                            uVar9 = *(uint *)(iVar7 + 0x14);
                                                            iVar7 = FUN_004283b0();
                                                            if (((iVar7 == 0) && (0xb < uVar9)) &&
                                                               (uVar9 == 0xc)) {
                                                              iVar7 = FUN_0048dfa0();
                                                              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                                dVar11 = _atof((char *)(iVar7 + 0x20
                                                                                       ));
                                                                local_4c = (float)dVar11;
                                                                local_100 = local_100 + 1;
                                                              }
                                                              else {
                                                                dVar11 = _atof(*(char **)(iVar7 + 
                                                  0x20));
                                                  local_4c = (float)dVar11;
                                                  local_100 = local_100 + 1;
                                                  }
                                                  }
                                                  else {
                                                    iVar7 = FUN_0048dfa0();
                                                    uVar9 = *(uint *)(iVar7 + 0x14);
                                                    iVar7 = FUN_004283b0();
                                                    if (((iVar7 == 0) && (0xc < uVar9)) &&
                                                       (uVar9 == 0xd)) {
                                                      iVar7 = FUN_0048dfa0();
                                                      if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                        local_88 = _atol((char *)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                      else {
                                                        local_88 = _atol(*(char **)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                    }
                                                    else {
                                                      iVar7 = FUN_0048dfa0();
                                                      uVar9 = *(uint *)(iVar7 + 0x14);
                                                      iVar7 = FUN_004283b0();
                                                      if (((iVar7 == 0) && (0xc < uVar9)) &&
                                                         (uVar9 == 0xd)) {
                                                        iVar7 = FUN_0048dfa0();
                                                        if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                          dVar11 = _atof((char *)(iVar7 + 0x20));
                                                          local_60 = (float)dVar11;
                                                          local_100 = local_100 + 1;
                                                        }
                                                        else {
                                                          dVar11 = _atof(*(char **)(iVar7 + 0x20));
                                                          local_60 = (float)dVar11;
                                                          local_100 = local_100 + 1;
                                                        }
                                                      }
                                                      else {
                                                        iVar7 = FUN_0048dfa0();
                                                        uVar9 = *(uint *)(iVar7 + 0x14);
                                                        iVar7 = FUN_004283b0();
                                                        if (((iVar7 == 0) && (0xd < uVar9)) &&
                                                           (uVar9 == 0xe)) {
                                                          iVar7 = FUN_0048dfa0();
                                                          if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                            dVar11 = _atof((char *)(iVar7 + 0x20));
                                                            local_7c = (float)dVar11;
                                                            local_100 = local_100 + 1;
                                                          }
                                                          else {
                                                            dVar11 = _atof(*(char **)(iVar7 + 0x20))
                                                            ;
                                                            local_7c = (float)dVar11;
                                                            local_100 = local_100 + 1;
                                                          }
                                                        }
                                                        else {
                                                          iVar7 = FUN_0048dfa0();
                                                          uVar9 = *(uint *)(iVar7 + 0x14);
                                                          iVar7 = FUN_004283b0();
                                                          if (((iVar7 == 0) && (0xf < uVar9)) &&
                                                             (uVar9 == 0x10)) {
                                                            iVar7 = FUN_0048dfa0();
                                                            if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                              dVar11 = _atof((char *)(iVar7 + 0x20))
                                                              ;
                                                              local_74 = (float)dVar11;
                                                              local_100 = local_100 + 1;
                                                            }
                                                            else {
                                                              dVar11 = _atof(*(char **)(iVar7 + 0x20
                                                                                       ));
                                                              local_74 = (float)dVar11;
                                                              local_100 = local_100 + 1;
                                                            }
                                                          }
                                                          else {
                                                            iVar7 = FUN_0048dfa0();
                                                            uVar9 = *(uint *)(iVar7 + 0x14);
                                                            iVar7 = FUN_004283b0();
                                                            if (((iVar7 == 0) && (0xe < uVar9)) &&
                                                               (uVar9 == 0xf)) {
                                                              iVar7 = FUN_0048dfa0();
                                                              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                                dVar11 = _atof((char *)(iVar7 + 0x20
                                                                                       ));
                                                                local_6c = (float)dVar11;
                                                                local_100 = local_100 + 1;
                                                              }
                                                              else {
                                                                dVar11 = _atof(*(char **)(iVar7 + 
                                                  0x20));
                                                  local_6c = (float)dVar11;
                                                  local_100 = local_100 + 1;
                                                  }
                                                  }
                                                  else {
                                                    iVar7 = FUN_0048dfa0();
                                                    uVar9 = *(uint *)(iVar7 + 0x14);
                                                    iVar7 = FUN_004283b0();
                                                    if (((iVar7 == 0) && (0xd < uVar9)) &&
                                                       (uVar9 == 0xe)) {
                                                      iVar7 = FUN_0048dfa0();
                                                      if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                        _atol((char *)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                      else {
                                                        _atol(*(char **)(iVar7 + 0x20));
                                                        local_100 = local_100 + 1;
                                                      }
                                                    }
                                                    else {
                                                      iVar7 = FUN_0048dfa0();
                                                      uVar9 = *(uint *)(iVar7 + 0x14);
                                                      iVar7 = FUN_004283b0();
                                                      if (((iVar7 == 0) && (0xc < uVar9)) &&
                                                         (uVar9 == 0xd)) {
                                                        iVar7 = FUN_0048dfa0();
                                                        if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                          dVar11 = _atof((char *)(iVar7 + 0x20));
                                                          local_54 = (float)dVar11;
                                                          local_100 = local_100 + 1;
                                                        }
                                                        else {
                                                          dVar11 = _atof(*(char **)(iVar7 + 0x20));
                                                          local_54 = (float)dVar11;
                                                          local_100 = local_100 + 1;
                                                        }
                                                      }
                                                      else {
                                                        iVar7 = FUN_0048dfa0();
                                                        uVar9 = *(uint *)(iVar7 + 0x14);
                                                        iVar7 = FUN_004283b0();
                                                        if (((iVar7 == 0) && (0xc < uVar9)) &&
                                                           (uVar9 == 0xd)) {
                                                          iVar7 = FUN_0048dfa0();
                                                          if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                            dVar11 = _atof((char *)(iVar7 + 0x20));
                                                            local_50 = (float)dVar11;
                                                            local_100 = local_100 + 1;
                                                          }
                                                          else {
                                                            dVar11 = _atof(*(char **)(iVar7 + 0x20))
                                                            ;
                                                            local_50 = (float)dVar11;
                                                            local_100 = local_100 + 1;
                                                          }
                                                        }
                                                        else {
                                                          iVar7 = FUN_0048dfa0();
                                                          uVar9 = *(uint *)(iVar7 + 0x14);
                                                          iVar7 = FUN_004283b0();
                                                          if (((iVar7 != 0) || (uVar9 < 0x10)) ||
                                                             (uVar9 != 0x10)) {
                                                            iVar7 = FUN_0048dfa0();
                                                            uVar9 = *(uint *)(iVar7 + 0x14);
                                                            iVar7 = FUN_004283b0();
                                                            if (((iVar7 == 0) && (0x14 < uVar9)) &&
                                                               (uVar9 == 0x15)) {
                                                              iVar7 = FUN_0048dfa0();
                                                              if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                                pcVar8 = (char *)(iVar7 + 0x20);
                                                              }
                                                              else {
                                                                pcVar8 = *(char **)(iVar7 + 0x20);
                                                              }
                                                              dVar11 = _atof(pcVar8);
                                                              local_f0 = (float)(((float10)dVar11 *
                                                                                 (float10)
                                                  3.1415927410125732) / (float10)180.0);
                                                  }
                                                  goto LAB_0049a737;
                                                  }
                                                  iVar7 = FUN_0048dfa0();
                                                  if (*(uint *)(iVar7 + 0x34) < 0x10) {
                                                    pcVar8 = (char *)(iVar7 + 0x20);
                                                  }
                                                  else {
                                                    pcVar8 = *(char **)(iVar7 + 0x20);
                                                  }
                                                  dVar11 = _atof(pcVar8);
                                                  local_100 = local_100 + 1;
                                                  local_ec = (float)(((float10)dVar11 *
                                                                     (float10)3.1415927410125732) /
                                                                    (float10)180.0);
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      goto LAB_00498d28;
    }
    if ((*(int *)(in_ECX + 0x34) == 0) ||
       ((uint)((*(int *)(in_ECX + 0x38) - *(int *)(in_ECX + 0x34)) / 0x38) <= local_100)) {
      FUN_005c393c();
    }
    FUN_00403990();
    local_100 = local_100 + 1;
  } while( true );
}

