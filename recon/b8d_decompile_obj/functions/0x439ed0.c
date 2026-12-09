// rea decompile_all
// name: FUN_00439ed0
// address: 0x439ed0
// body: available
// range: 0x439ed0-0x43a379 inclusive
// range: 0x43a380-0x43a8a1 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00439ed0(int param_1)

{
  int *piVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  float unaff_EBX;
  float unaff_EBP;
  float unaff_ESI;
  uint uVar6;
  int *piVar7;
  undefined4 *puVar8;
  int *piStack_680;
  int *piStack_67c;
  float fStack_678;
  float fStack_674;
  int *piStack_670;
  int *piStack_66c;
  float fStack_668;
  float fStack_664;
  int *piStack_660;
  float fStack_65c;
  int *piStack_658;
  float fStack_654;
  int *piStack_650;
  int *piStack_64c;
  undefined4 uStack_648;
  float fStack_644;
  undefined4 uStack_640;
  float fStack_63c;
  float fStack_638;
  float fStack_634;
  float fStack_630;
  float fStack_62c;
  float fStack_628;
  float fStack_624;
  float fStack_620;
  float fStack_61c;
  int iStack_618;
  float fStack_614;
  float fStack_610;
  uint uStack_60c;
  float fStack_608;
  float fStack_604;
  float fStack_600;
  float fStack_5fc;
  uint local_5f8;
  float fStack_5f4;
  float fStack_5f0;
  int local_5ec;
  float fStack_5e8;
  int iStack_5e4;
  int *piStack_5e0;
  int *piStack_5dc;
  undefined4 uStack_5d8;
  float fStack_5d4;
  float fStack_5d0;
  int iStack_5cc;
  int *piStack_5c0;
  float fStack_5bc;
  int *piStack_5b8;
  float fStack_5b4;
  undefined1 auStack_5ac [4];
  float fStack_5a8;
  int *piStack_5a4;
  float fStack_5a0;
  float fStack_59c;
  float fStack_598;
  float fStack_594;
  int *piStack_590;
  float fStack_58c;
  float fStack_588;
  int *piStack_584;
  float fStack_580;
  float fStack_57c;
  float fStack_578;
  float fStack_574;
  float fStack_570;
  int *piStack_56c;
  undefined4 auStack_568 [4];
  float fStack_558;
  int iStack_554;
  float fStack_550;
  int iStack_54c;
  float fStack_548;
  int iStack_544;
  int *piStack_540;
  int iStack_53c;
  float fStack_538;
  float fStack_534;
  float fStack_530;
  int iStack_52c;
  float fStack_528;
  int iStack_524;
  int *piStack_520;
  int *piStack_51c;
  undefined4 uStack_518;
  undefined4 auStack_4fc [317];
  uint local_8;
  
  local_8 = 0;
  if (*(int *)(param_1 + 0xbc) != 0) {
    local_5f8 = 1;
    local_5ec = 0;
    do {
      uVar5 = local_5f8;
      if (local_8 != 0) {
        local_8 = 0;
      }
      piVar1 = *(int **)(local_5ec + *(int *)(param_1 + 0xb4));
      iVar3 = (**(code **)(*piVar1 + 0x44))();
      iStack_618 = iVar3;
      (**(code **)(*piVar1 + 0x60))(&fStack_630);
      (**(code **)(*piVar1 + 0x8c))(&piStack_66c);
      (**(code **)(*piVar1 + 0x74))(&fStack_5f0);
      fStack_534 = fStack_5f4;
      fStack_530 = fStack_5f0;
      iStack_52c = local_5ec;
      fStack_528 = fStack_5e8;
      iStack_524 = iStack_5e4;
      piStack_520 = piStack_5e0;
      piStack_51c = piStack_5dc;
      uStack_518 = uStack_5d8;
      iStack_54c = local_5ec;
      iStack_554 = local_5ec;
      fStack_548 = fStack_5e8;
      iStack_544 = iStack_5e4;
      iStack_53c = iStack_5e4;
      piStack_540 = piStack_5e0;
      fStack_550 = fStack_5e8 - 8.0;
      fStack_538 = (float)piStack_5e0 - 8.0;
      fStack_574 = fStack_5f4;
      fStack_570 = fStack_5f0;
      piStack_56c = piStack_5dc;
      auStack_568[0] = uStack_5d8;
      (**(code **)(*piVar1 + 0x68))(&fStack_57c,auStack_5ac);
      uStack_60c = uVar5;
      if (uVar5 < *(uint *)(param_1 + 0xbc)) {
        do {
          piVar7 = *(int **)(*(int *)(param_1 + 0xb4) + uStack_60c * 4);
          piStack_66c = piVar7;
          iVar4 = (**(code **)(*piVar7 + 0x44))();
          if (((((iVar3 != 0) && ((*(ushort *)(piVar7 + 0xc) & 1) != 0)) &&
               ((*(ushort *)(piVar7 + 0xc) & 2) != 0)) &&
              ((*(ushort *)(piVar7 + 0x1b) & *(ushort *)(iVar3 + 0x218)) != 0)) ||
             (((iVar4 != 0 && ((*(ushort *)(piVar1 + 0xc) & 1) != 0)) &&
              (((*(ushort *)(piVar1 + 0xc) & 2) != 0 &&
               ((*(ushort *)(piVar1 + 0x1b) & *(ushort *)(iVar4 + 0x218)) != 0)))))) {
            fStack_5f4 = fStack_630 + fStack_570;
            fStack_608 = fStack_5a0 + fStack_5f4;
            if (fStack_668 <= 0.0) {
              fStack_5f4 = fStack_668 + fStack_5f4;
            }
            else {
              fStack_608 = fStack_608 + fStack_668;
            }
            fStack_5f0 = fStack_62c + (float)piStack_56c;
            fStack_604 = fStack_59c + fStack_5f0;
            if (fStack_664 <= 0.0) {
              fStack_5f0 = fStack_5f0 + fStack_664;
            }
            else {
              fStack_604 = fStack_664 + fStack_604;
            }
            (**(code **)(*piVar7 + 0x60))(&fStack_620);
            (**(code **)(*piVar7 + 0x8c))(&fStack_63c);
            (**(code **)(*piVar7 + 0x68))(&fStack_580,&fStack_588);
            fStack_600 = fStack_620 + fStack_578;
            fStack_614 = fStack_580 + fStack_600;
            if (fStack_638 <= 0.0) {
              fStack_600 = fStack_638 + fStack_600;
            }
            else {
              fStack_614 = fStack_614 + fStack_638;
            }
            fStack_5fc = fStack_61c + fStack_574;
            fStack_610 = fStack_57c + fStack_5fc;
            if (fStack_634 <= 0.0) {
              fStack_5fc = fStack_5fc + fStack_634;
            }
            else {
              fStack_610 = fStack_634 + fStack_610;
            }
            if ((NAN(fStack_600) || NAN(fStack_5f4)) ||
                fStack_600 < fStack_5f4 == (fStack_600 == fStack_5f4)) {
              if (fStack_600 < fStack_608) goto LAB_0043a2b1;
            }
            else if (fStack_5f4 < fStack_614) {
LAB_0043a2b1:
              if ((NAN(fStack_5fc) || NAN(fStack_5f0)) ||
                  fStack_5fc < fStack_5f0 == (fStack_5fc == fStack_5f0)) {
                if (fStack_5fc < fStack_604) goto LAB_0043a2f5;
              }
              else if (fStack_5f0 < fStack_610) {
LAB_0043a2f5:
                piStack_680 = (int *)0x3f800000;
                (**(code **)(*piVar7 + 0x74))(&fStack_5e8);
                fStack_628 = fStack_630 - fStack_620;
                fStack_624 = fStack_62c - fStack_61c;
                fStack_674 = fStack_668 - fStack_638;
                piStack_670 = (int *)(fStack_664 - fStack_634);
                if ((*(byte *)(piVar1[0xb] + 6) & 1) == 0) {
                  if (((*(byte *)(piVar7[0xb] + 6) & 1) != 0) && (-0.0001 < fStack_634)) {
                    piStack_650 = piStack_5e0;
                    piStack_658 = piStack_5e0;
                    piStack_64c = piStack_5dc;
                    uStack_648 = uStack_5d8;
                    uStack_640 = uStack_5d8;
                    fStack_644 = fStack_5d4;
                    fStack_654 = (float)piStack_5dc - 8.0;
                    fStack_63c = fStack_5d4 - 8.0;
                    fStack_65c = -fStack_674;
                    piStack_660 = (int *)-(float)piStack_670;
                    fStack_598 = -fStack_628;
                    fStack_594 = -fStack_624;
                    fStack_588 = fStack_65c;
                    piStack_584 = piStack_660;
                    cVar2 = FUN_00438770(auStack_568,&fStack_588,&piStack_67c,&piStack_680);
                    if (cVar2 != '\0') {
                      piStack_67c = (int *)-(float)piStack_67c;
                      fStack_678 = -fStack_678;
                      fStack_5a8 = fStack_65c;
                      piStack_5a4 = piStack_660;
                      fStack_674 = fStack_65c;
                      piStack_670 = piStack_660;
                      piStack_5b8 = piStack_67c;
                      fStack_5b4 = fStack_678;
                      goto LAB_0043a597;
                    }
                  }
                }
                else {
                  if ((*(byte *)(piVar7[0xb] + 6) & 1) == 0) {
                    if (fStack_664 <= -0.0001) goto LAB_0043a804;
                    fStack_558 = fStack_5e8;
                    iStack_554 = iStack_5e4;
                    fStack_550 = fStack_5d0;
                    iStack_54c = iStack_5cc;
                    cVar2 = FUN_00438770(&fStack_558,&fStack_674,&piStack_67c,&piStack_680);
                  }
                  else {
                    uVar5 = 0;
                    do {
                      uVar6 = uVar5 + 8;
                      *(undefined4 *)((int)&piStack_658 + uVar5) =
                           *(undefined4 *)(auStack_5ac + (uVar5 - 0x3c));
                      *(undefined4 *)((int)&fStack_654 + uVar5) =
                           *(undefined4 *)(auStack_5ac + (uVar5 - 0x38));
                      uVar5 = uVar6;
                    } while (uVar6 < 0x20);
                    cVar2 = FUN_004389c0(&fStack_528,4,&piStack_658,4,&fStack_628,&fStack_674,
                                         &piStack_67c,&piStack_680);
                  }
                  if (cVar2 != '\0') {
LAB_0043a597:
                    if ((iVar3 == 0) ||
                       ((*(ushort *)(piVar7 + 0x1b) & *(ushort *)(iVar3 + 0x21a)) == 0)) {
                      if ((iVar4 != 0) &&
                         ((*(ushort *)(piVar1 + 0x1b) & *(ushort *)(iVar4 + 0x21a)) != 0)) {
                        piStack_660 = (int *)-(float)piStack_67c;
                        fStack_65c = -fStack_678;
                        piStack_590 = piStack_660;
                        fStack_58c = fStack_65c;
                        FUN_00439bc0(&piStack_590,piStack_680,&fStack_674,&fStack_668);
                        piStack_5c0 = piStack_660;
                        fStack_5bc = fStack_65c;
                        piStack_658 = piStack_660;
                        fStack_654 = fStack_65c;
                        piStack_650 = piStack_680;
                        uStack_648 = 0;
                        piStack_64c = piVar1;
                        (**(code **)(*piStack_66c + 0x38))(&piStack_658,&fStack_620,&fStack_638);
                        iVar3 = iStack_618;
                        piVar7 = piStack_66c;
                      }
                    }
                    else if ((iVar4 == 0) ||
                            ((*(ushort *)(piVar1 + 0x1b) & *(ushort *)(iVar4 + 0x21a)) == 0)) {
                      FUN_00439bc0(&piStack_67c,piStack_680,&fStack_674,&fStack_638);
                      piStack_658 = piStack_67c;
                      fStack_654 = fStack_678;
                      piStack_64c = piStack_66c;
                      piStack_650 = piStack_680;
                      uStack_648 = 0;
                      (**(code **)(*piVar1 + 0x38))(&piStack_658,&fStack_630,&fStack_668);
                      iVar3 = iStack_618;
                      piVar7 = piStack_66c;
                    }
                    else {
                      FUN_00439cf0(&piStack_67c,piStack_680,iVar3,iVar4);
                      piVar7 = piStack_66c;
                      piStack_658 = piStack_67c;
                      fStack_654 = fStack_678;
                      piStack_650 = piStack_680;
                      piStack_64c = piStack_66c;
                      uStack_648 = 0;
                      (**(code **)(*piVar1 + 0x38))(&piStack_658,&fStack_630,&fStack_668);
                      fStack_664 = -unaff_EBP;
                      piStack_660 = (int *)-unaff_EBX;
                      fStack_654 = 0.0;
                      fStack_65c = unaff_ESI;
                      piStack_658 = piVar1;
                      fStack_5bc = fStack_664;
                      piStack_5b8 = piStack_660;
                      (**(code **)(*piVar7 + 0x38))(&fStack_664,&fStack_62c,&fStack_644);
                      iVar3 = iStack_618;
                      piVar7 = piStack_66c;
                    }
                    piStack_658 = piStack_67c;
                    fStack_654 = fStack_678;
                    uStack_648 = 0;
                    piStack_650 = piStack_680;
                    piStack_64c = piVar7;
                    FUN_0043ac00();
                  }
                }
              }
            }
          }
LAB_0043a804:
          uStack_60c = uStack_60c + 1;
        } while (uStack_60c < *(uint *)(param_1 + 0xbc));
        uVar5 = local_5f8;
      }
      uVar6 = 0;
      if (local_8 != 0) {
        puVar8 = auStack_4fc;
        do {
          (**(code **)(*(int *)*puVar8 + 0x34))(piVar1);
          (**(code **)(*piVar1 + 0x34))(*puVar8);
          uVar6 = uVar6 + 1;
          puVar8 = puVar8 + 5;
        } while (uVar6 < local_8);
        uVar5 = local_5f8;
      }
      local_5ec = local_5ec + 4;
      local_5f8 = uVar5 + 1;
    } while (uVar5 < *(uint *)(param_1 + 0xbc));
  }
  return;
}

