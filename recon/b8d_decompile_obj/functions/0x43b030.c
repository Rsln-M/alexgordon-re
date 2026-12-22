// rea decompile_all
// name: FUN_0043b030
// address: 0x43b030
// body: available
// range: 0x43b030-0x43b5a3 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043b030(int param_1,ushort param_2,int *param_3,char param_4,char param_5)

{
  float fVar1;
  float fVar2;
  int *piVar3;
  float fVar4;
  float fVar5;
  char cVar6;
  float *in_EAX;
  float *in_ECX;
  float *in_EDX;
  uint uVar7;
  float *unaff_EDI;
  float local_f4;
  float local_f0;
  float local_ec;
  float local_e8;
  float local_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float fStack_d4;
  float local_d0;
  float local_cc;
  float fStack_c8;
  float fStack_c4;
  double local_c0;
  float fStack_b8;
  float fStack_b4;
  double local_b0;
  float local_a8;
  float local_a4;
  float local_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  undefined4 local_78;
  undefined4 local_74;
  float local_70;
  float local_6c;
  float fStack_68;
  float fStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  double local_8;
  
  local_a8 = *in_ECX;
  local_78 = 0;
  local_74 = 0;
  fVar1 = *in_EDX;
  local_a4 = in_ECX[1];
  local_8 = (double)local_a8;
  local_70 = fVar1 - local_a8;
  local_d0 = *in_EAX;
  local_cc = in_EAX[1];
  local_f4 = in_EDX[1];
  local_6c = local_f4 - local_a4;
  fVar2 = *in_ECX;
  if (fVar1 <= fVar2) {
    local_f0 = *in_EDX + 0.0;
    local_e8 = (fVar2 - fVar1) + local_f0;
    if (0.0 < local_d0) {
      local_e8 = local_d0 + local_e8;
      goto LAB_0043b12c;
    }
  }
  else {
    local_f0 = *in_ECX + 0.0;
    local_e8 = (fVar1 - fVar2) + local_f0;
    if (0.0 < local_d0) {
      local_e8 = local_d0 + local_e8;
      goto LAB_0043b12c;
    }
  }
  local_f0 = local_d0 + local_f0;
LAB_0043b12c:
  local_b0 = (double)local_d0;
  if (local_f4 <= in_ECX[1]) {
    local_ec = in_EDX[1];
    local_f4 = in_ECX[1] - in_EDX[1];
  }
  else {
    local_ec = in_ECX[1];
    local_f4 = local_f4 - in_ECX[1];
  }
  local_ec = local_ec + 0.0;
  local_e4 = local_f4 + local_ec;
  if (local_cc <= 0.0) {
    local_ec = local_cc + local_ec;
  }
  else {
    local_e4 = local_cc + local_e4;
  }
  local_c0 = (double)local_cc;
  uVar7 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    do {
      piVar3 = *(int **)(*(int *)(param_1 + 4) + uVar7 * 4);
      if ((((piVar3 != param_3) && ((*(byte *)(piVar3 + 0xc) & 1) != 0)) &&
          ((*(ushort *)(piVar3 + 0x1b) & param_2) != 0)) &&
         (((*(byte *)(piVar3[0xb] + 6) & 1) == 0 || (param_4 == '\0')))) {
        (**(code **)(*piVar3 + 0x60))(&local_a0);
        (**(code **)(*piVar3 + 0x8c))(&fStack_9c);
        (**(code **)(*piVar3 + 0x68))(&fStack_88,&fStack_90);
        fStack_d8 = local_a0 + fStack_80;
        fStack_e0 = fStack_88 + fStack_d8;
        if (fStack_98 <= 0.0) {
          fStack_d8 = fStack_98 + fStack_d8;
        }
        else {
          fStack_e0 = fStack_e0 + fStack_98;
        }
        fStack_d4 = fStack_9c + fStack_7c;
        fStack_dc = fStack_84 + fStack_d4;
        if (fStack_94 <= 0.0) {
          fStack_d4 = fStack_d4 + fStack_94;
        }
        else {
          fStack_dc = fStack_94 + fStack_dc;
        }
        if ((NAN(fStack_d8) || NAN(local_f0)) || fStack_d8 < local_f0 == (fStack_d8 == local_f0)) {
          if (fStack_d8 <= local_e8) goto LAB_0043b2f5;
        }
        else if (local_f0 <= fStack_e0) {
LAB_0043b2f5:
          if ((NAN(fStack_d4) || NAN(local_ec)) || fStack_d4 < local_ec == (fStack_d4 == local_ec))
          {
            if (fStack_d4 <= local_e4) goto LAB_0043b32d;
          }
          else if (local_ec <= fStack_dc) {
LAB_0043b32d:
            (**(code **)(*piVar3 + 0x74))(&uStack_60);
            fStack_b8 = (float)local_8 - local_a0;
            fStack_b4 = local_a4 - fStack_9c;
            fStack_c8 = (float)local_b0 - fStack_98;
            fStack_c4 = local_cc - fStack_94;
            if ((*(byte *)(piVar3[0xb] + 6) & 1) == 0) {
              if (-9.999999747378752e-05 < local_c0) {
                uStack_38 = uStack_60;
                uStack_34 = uStack_5c;
                uStack_30 = uStack_48;
                uStack_2c = uStack_44;
                local_f4 = 1.0;
                cVar6 = FUN_00438520(&uStack_38,&fStack_c8,&fStack_90,&local_f4);
                if (((cVar6 != '\0') && (local_f4 < unaff_EDI[2])) &&
                   ((fVar4 = (float)local_b0 * fStack_90 + (float)local_c0 * fStack_8c,
                    fVar1 = local_f4, fVar2 = fStack_8c, fVar5 = fStack_90, fVar4 < 0.0 ||
                    (local_f4 = fVar4, param_5 != '\0')))) goto LAB_0043b496;
              }
            }
            else {
              uStack_28 = uStack_60;
              uStack_24 = uStack_5c;
              uStack_20 = uStack_58;
              uStack_1c = uStack_54;
              uStack_18 = uStack_50;
              uStack_14 = uStack_4c;
              uStack_10 = uStack_48;
              uStack_c = uStack_44;
              local_f4 = 1.0;
              cVar6 = FUN_004389c0(&local_78,2,&uStack_28,4,&fStack_b8,&fStack_c8,&fStack_68,
                                   &local_f4);
              if (((cVar6 != '\0') && (local_f4 < unaff_EDI[2])) &&
                 (fVar4 = (float)local_b0 * fStack_68 + (float)local_c0 * fStack_64,
                 fVar1 = local_f4, fVar2 = fStack_64, fVar5 = fStack_68, local_f4 = fVar4,
                 fVar4 < 0.0)) {
LAB_0043b496:
                local_f4 = fVar4;
                unaff_EDI[4] = 0.0;
                unaff_EDI[2] = fVar1;
                unaff_EDI[3] = (float)piVar3;
                *unaff_EDI = fVar5;
                unaff_EDI[1] = fVar2;
              }
            }
          }
        }
      }
      uVar7 = uVar7 + 1;
    } while (uVar7 < *(uint *)(param_1 + 0xc));
  }
  return;
}

