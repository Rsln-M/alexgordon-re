// rea decompile_all
// name: FUN_00431710
// address: 0x431710
// body: available
// range: 0x431710-0x431f4e inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00431710(int param_1)

{
  float fVar1;
  ushort uVar2;
  int iVar3;
  ushort *puVar4;
  int extraout_ECX;
  int extraout_ECX_00;
  undefined4 unaff_EBX;
  int iVar5;
  float10 fVar6;
  int local_94;
  int local_7c;
  float local_78;
  float local_74;
  float local_68;
  undefined1 local_48 [72];
  
  for (iVar3 = *(int *)(param_1 + 0x1c); iVar3 != 0; iVar3 = *(int *)(iVar3 + 0x30)) {
    puVar4 = *(ushort **)(iVar3 + 0x2c);
    fVar6 = (float10)FUN_0042bc60((float)(*(int *)(puVar4 + 10) * *(int *)(iVar3 + 0x24)) /
                                  (float)*(int *)(iVar3 + 0x28),0x3f800000);
    fVar1 = (float)fVar6;
    if (fVar1 <= *(float *)(puVar4 + 8)) {
      fVar1 = fVar1 / *(float *)(puVar4 + 8);
      local_78 = *(float *)(puVar4 + 0x10) +
                 fVar1 * (*(float *)(puVar4 + 0x1c) - *(float *)(puVar4 + 0x10));
      local_74 = (*(float *)(puVar4 + 0x1e) - *(float *)(puVar4 + 0x12)) * fVar1 +
                 *(float *)(puVar4 + 0x12);
      local_68 = (*(float *)(puVar4 + 0x24) - *(float *)(puVar4 + 0x18)) * fVar1 +
                 *(float *)(puVar4 + 0x18);
      fVar1 = (*(float *)(puVar4 + 0x26) - *(float *)(puVar4 + 0x1a)) * fVar1 +
              *(float *)(puVar4 + 0x1a);
    }
    else {
      fVar1 = (fVar1 - *(float *)(puVar4 + 8)) / (1.0 - *(float *)(puVar4 + 8));
      local_78 = *(float *)(puVar4 + 0x1c) +
                 fVar1 * (*(float *)(puVar4 + 0x28) - *(float *)(puVar4 + 0x1c));
      local_74 = (*(float *)(puVar4 + 0x2a) - *(float *)(puVar4 + 0x1e)) * fVar1 +
                 *(float *)(puVar4 + 0x1e);
      local_68 = (*(float *)(puVar4 + 0x30) - *(float *)(puVar4 + 0x24)) * fVar1 +
                 *(float *)(puVar4 + 0x24);
      fVar1 = (*(float *)(puVar4 + 0x32) - *(float *)(puVar4 + 0x26)) * fVar1 +
              *(float *)(puVar4 + 0x26);
    }
    FUN_004d2840();
    if ((*puVar4 & 0x10) == 0) {
      FUN_004d2860();
    }
    else {
      FUN_004d2860();
      FUN_004af570((int)ROUND(*(float *)(iVar3 + 0x20) * local_68),(int)ROUND(fVar1));
      FUN_004d2810();
    }
    fVar1 = (float)(*(int *)(*(int *)(puVar4 + 0x34) + 0x28) /
                   *(int *)(*(int *)(puVar4 + 0x34) + 0x2c));
    uVar2 = *puVar4;
    if ((uVar2 & 0x200) == 0) {
      if ((uVar2 & 4) == 0) {
        if ((uVar2 & 8) == 0) {
          FUN_004d3ed0();
        }
        else {
          iVar5 = *(int *)(*(int *)(puVar4 + 0x34) + 0x24) / 2;
          FUN_004d3e40(unaff_EBX,(*(float *)(iVar3 + 4) + *(float *)(param_1 + 0x14)) - (float)iVar5
                       ,(*(float *)(iVar3 + 8) + *(float *)(param_1 + 0x18)) - fVar1 * 0.5,
                       (double)(*(float *)(iVar3 + 0x14) + local_74),iVar5,(int)ROUND(fVar1) / 2);
        }
      }
      else {
        FUN_004eb350();
        FUN_004eb440(local_78,local_78);
        if ((*puVar4 & 8) != 0) {
          FUN_004eb400(*(float *)(iVar3 + 0x14) + local_74);
        }
        FUN_004d3dd0(unaff_EBX,*(float *)(iVar3 + 4) + *(float *)(param_1 + 0x14),
                     *(float *)(iVar3 + 8) + *(float *)(param_1 + 0x18),local_48);
      }
    }
    else {
      thunk_FUN_004eb130();
      FUN_004eb260((float)*(int *)(extraout_ECX + 0x24) * *(float *)(puVar4 + 0xc),
                   (float)*(int *)(extraout_ECX + 0x28) * *(float *)(puVar4 + 0xe));
      FUN_004eb2a0(*(float *)(iVar3 + 0x14) + local_74);
      FUN_004eb310(local_78,local_78);
      FUN_004d3310();
    }
  }
  local_94 = 0;
  if (0 < *(int *)(param_1 + 0xc)) {
    local_7c = 0;
    do {
      iVar3 = *(int *)(param_1 + 0x10) + local_7c;
      if (((((*(byte *)(*(int *)(param_1 + 0x10) + 0x38 + local_7c) & 1) != 0) &&
           (puVar4 = *(ushort **)(iVar3 + 0x2c), puVar4 != (ushort *)0x0)) &&
          (iVar5 = *(int *)(iVar3 + 0x24), -1 < iVar5)) && (-1 < iVar5 - *(int *)(iVar3 + 0x3c))) {
        fVar6 = (float10)FUN_0042bc60((float)(*(int *)(puVar4 + 10) * iVar5) /
                                      (float)*(int *)(iVar3 + 0x28),0x3f800000);
        fVar1 = (float)fVar6;
        if (fVar1 <= *(float *)(puVar4 + 8)) {
          fVar1 = fVar1 / *(float *)(puVar4 + 8);
          local_78 = *(float *)(puVar4 + 0x10) +
                     fVar1 * (*(float *)(puVar4 + 0x1c) - *(float *)(puVar4 + 0x10));
          local_74 = (*(float *)(puVar4 + 0x1e) - *(float *)(puVar4 + 0x12)) * fVar1 +
                     *(float *)(puVar4 + 0x12);
          local_68 = (*(float *)(puVar4 + 0x24) - *(float *)(puVar4 + 0x18)) * fVar1 +
                     *(float *)(puVar4 + 0x18);
          fVar1 = (*(float *)(puVar4 + 0x26) - *(float *)(puVar4 + 0x1a)) * fVar1 +
                  *(float *)(puVar4 + 0x1a);
        }
        else {
          fVar1 = (fVar1 - *(float *)(puVar4 + 8)) / (1.0 - *(float *)(puVar4 + 8));
          local_78 = *(float *)(puVar4 + 0x1c) +
                     fVar1 * (*(float *)(puVar4 + 0x28) - *(float *)(puVar4 + 0x1c));
          local_74 = (*(float *)(puVar4 + 0x2a) - *(float *)(puVar4 + 0x1e)) * fVar1 +
                     *(float *)(puVar4 + 0x1e);
          local_68 = (*(float *)(puVar4 + 0x30) - *(float *)(puVar4 + 0x24)) * fVar1 +
                     *(float *)(puVar4 + 0x24);
          fVar1 = (*(float *)(puVar4 + 0x32) - *(float *)(puVar4 + 0x26)) * fVar1 +
                  *(float *)(puVar4 + 0x26);
        }
        FUN_004d2840();
        if ((*puVar4 & 0x10) == 0) {
          FUN_004d2860();
        }
        else {
          FUN_004d2860();
          FUN_004af570((int)ROUND(*(float *)(iVar3 + 0x20) * local_68),(int)ROUND(fVar1));
          FUN_004d2810();
        }
        fVar1 = (float)(*(int *)(*(int *)(puVar4 + 0x34) + 0x28) /
                       *(int *)(*(int *)(puVar4 + 0x34) + 0x2c));
        uVar2 = *puVar4;
        if ((uVar2 & 0x200) == 0) {
          if ((uVar2 & 4) == 0) {
            if ((uVar2 & 8) == 0) {
              FUN_004d3ed0();
            }
            else {
              iVar5 = *(int *)(*(int *)(puVar4 + 0x34) + 0x24) / 2;
              FUN_004d3e40(unaff_EBX,
                           (*(float *)(iVar3 + 4) + *(float *)(param_1 + 0x14)) - (float)iVar5,
                           (*(float *)(iVar3 + 8) + *(float *)(param_1 + 0x18)) - fVar1 * 0.5,
                           (double)(*(float *)(iVar3 + 0x14) + local_74),iVar5,(int)ROUND(fVar1) / 2
                          );
            }
          }
          else {
            FUN_004eb350();
            FUN_004eb440(local_78,local_78);
            if ((*puVar4 & 8) != 0) {
              FUN_004eb400(*(float *)(iVar3 + 0x14) + local_74);
            }
            FUN_004d3dd0(unaff_EBX,*(float *)(iVar3 + 4) + *(float *)(param_1 + 0x14),
                         *(float *)(iVar3 + 8) + *(float *)(param_1 + 0x18),local_48);
          }
        }
        else {
          thunk_FUN_004eb130();
          FUN_004eb260((float)*(int *)(extraout_ECX_00 + 0x24) * *(float *)(puVar4 + 0xc),
                       (float)*(int *)(extraout_ECX_00 + 0x28) * *(float *)(puVar4 + 0xe));
          FUN_004eb2a0(*(float *)(iVar3 + 0x14) + local_74);
          FUN_004eb310(local_78,local_78);
          FUN_004d3310();
        }
      }
      local_7c = local_7c + 0x108;
      local_94 = local_94 + 1;
    } while (local_94 < *(int *)(param_1 + 0xc));
  }
  FUN_004d2840();
  FUN_004d2860();
  return;
}

