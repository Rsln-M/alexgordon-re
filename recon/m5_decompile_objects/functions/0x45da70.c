// rea decompile_all
// name: FUN_0045da70
// address: 0x45da70
// body: available
// range: 0x45da70-0x45e2f2 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


/* WARNING (jumptable): Unable to track spacebase fully for stack */

void FUN_0045da70(void)

{
  ushort *puVar1;
  undefined1 uVar2;
  short sVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  float fVar7;
  float fVar8;
  char cVar9;
  float *pfVar10;
  int in_ECX;
  float10 fVar11;
  float local_30;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  
  *(int *)(in_ECX + 0x1e4) = *(int *)(in_ECX + 0x1e4) + 10;
  *(undefined4 *)(in_ECX + 0x1d4) = 0;
  uVar4 = *(uint *)(in_ECX + 0x1e4);
  *(undefined4 *)(in_ECX + 0x1d0) = 0;
  local_20 = 0.0;
  sVar3 = *(short *)(in_ECX + 0x202);
  local_1c = 0.0;
  if ((sVar3 == 0) || (iVar5 = *(int *)(in_ECX + 0x204), iVar5 < 1)) goto LAB_0045db79;
  iVar6 = *(int *)(in_ECX + 0x208);
  if (*(char *)(in_ECX + 0x200) == '\0') {
    if (iVar6 < 1) goto LAB_0045db79;
    *(int *)(in_ECX + 0x208) = iVar6 + -1;
    fVar11 = (float10)FUN_0045d9f0((float)(iVar6 + -1) / (float)iVar5,0x40000000);
LAB_0045db6d:
    fVar11 = (float10)(int)sVar3 * fVar11 + (float10)0;
  }
  else {
    if (iVar6 < iVar5) {
      *(int *)(in_ECX + 0x208) = iVar6 + 1;
      fVar11 = (float10)FUN_0045d9f0((float)(iVar6 + 1) / (float)iVar5,0x40000000);
      goto LAB_0045db6d;
    }
    fVar11 = (float10)(int)sVar3 + (float10)0;
  }
  local_28 = (float)(int)sVar3;
  local_1c = (float)fVar11;
LAB_0045db79:
  switch(*(undefined4 *)(in_ECX + 0x244)) {
  case 0:
    if (*(char *)(in_ECX + 0x200) != '\0') {
      *(undefined1 *)(in_ECX + 0x1f8) = 0;
      if ((*(int *)(in_ECX + 0x1fc) < 1) &&
         ((*(char *)(in_ECX + 0x1f1) == '\0' || (*(int *)(in_ECX + 500) == 0)))) {
        FUN_0045d650(0);
        *(undefined4 *)(in_ECX + 0x1e4) = 0;
      }
      else {
        *(undefined1 *)(in_ECX + 0x23f) = 0;
        *(undefined1 *)(in_ECX + 0x240) = 0;
        *(undefined4 *)(in_ECX + 0x244) = 2;
        *(undefined4 *)(in_ECX + 0x1e4) = 0;
      }
    }
    break;
  case 1:
    if ((*(short *)(in_ECX + 0x1e8) != 0) || (*(short *)(in_ECX + 0x1ea) != 0)) {
      if ((*(char *)(in_ECX + 0x23f) == '\0') &&
         ((499 < *(int *)(in_ECX + 0x1ec) && (*(int *)(in_ECX + 0x1ec) - 500U <= uVar4)))) {
        FUN_004086f0("ELEVATOR_FINISH",0x3f800000);
        *(undefined1 *)(in_ECX + 0x23f) = 1;
      }
      if ((*(char *)(in_ECX + 0x240) == '\0') && (499 < *(int *)(in_ECX + 0x1ec))) {
        FUN_004086f0("ELEVATOR_START",0x3f800000);
        *(undefined1 *)(in_ECX + 0x240) = 1;
      }
    }
    fVar7 = *(float *)(in_ECX + 0x1ec);
    if (0 < (int)fVar7) {
      fVar8 = *(float *)(in_ECX + 0x1e4);
      if ((uint)fVar7 < (uint)fVar8) {
        if (*(char *)(in_ECX + 0x1f0) == '\0') {
          cVar9 = FUN_0045e880();
          if (cVar9 == '\0') {
            fVar7 = (float)(int)*(short *)(in_ECX + 0x1e8);
            local_24 = (float)(int)*(short *)(in_ECX + 0x1ea);
          }
          else {
            fVar11 = (float10)FUN_0045e5c0(0x3f800000);
            FUN_0045e5f0((float)fVar11);
          }
          local_20 = fVar7 + 0.0;
          local_1c = local_24 + local_1c;
          pfVar10 = (float *)FUN_0041f9c0(0xc0000000);
          fVar7 = pfVar10[1];
          *(float *)(in_ECX + 0x1c0) = *pfVar10 + *(float *)(in_ECX + 0x21c);
          *(float *)(in_ECX + 0x1c4) = fVar7 + *(float *)(in_ECX + 0x220);
          *(float *)(in_ECX + 0x1c8) =
               *(float *)(in_ECX + 0x224) + (float)(int)*(short *)(in_ECX + 0x20e);
          *(float *)(in_ECX + 0x1cc) =
               *(float *)(in_ECX + 0x228) + (float)(int)*(short *)(in_ECX + 0x210);
          pfVar10 = (float *)FUN_0041f9c0(0xc0000000);
          fVar7 = pfVar10[1];
          *(float *)(in_ECX + 0x14) = *(float *)(in_ECX + 0x22c) + *pfVar10;
          *(float *)(in_ECX + 0x18) = fVar7 + *(float *)(in_ECX + 0x230);
          *(float *)(in_ECX + 0x1c) =
               (float)(int)*(short *)(in_ECX + 0x20e) + *(float *)(in_ECX + 0x234);
          *(float *)(in_ECX + 0x20) =
               *(float *)(in_ECX + 0x238) + (float)(int)*(short *)(in_ECX + 0x210);
          cVar9 = *(char *)(in_ECX + 0x218);
          if (cVar9 != '\0') {
            *(undefined1 *)(in_ECX + 0x41) = 0;
            *(undefined1 *)(in_ECX + 0x3d) = 0;
            *(undefined1 *)(in_ECX + 0x39) = 0;
            *(undefined1 *)(in_ECX + 0x35) = 0;
          }
        }
        else {
          *(undefined4 *)(in_ECX + 0x1c0) = *(undefined4 *)(in_ECX + 0x21c);
          *(undefined4 *)(in_ECX + 0x1c4) = *(undefined4 *)(in_ECX + 0x220);
          *(undefined4 *)(in_ECX + 0x1c8) = *(undefined4 *)(in_ECX + 0x224);
          *(undefined4 *)(in_ECX + 0x1cc) = *(undefined4 *)(in_ECX + 0x228);
          *(undefined4 *)(in_ECX + 0x14) = *(undefined4 *)(in_ECX + 0x22c);
          *(undefined4 *)(in_ECX + 0x18) = *(undefined4 *)(in_ECX + 0x230);
          *(undefined4 *)(in_ECX + 0x1c) = *(undefined4 *)(in_ECX + 0x234);
          *(undefined4 *)(in_ECX + 0x20) = *(undefined4 *)(in_ECX + 0x238);
          cVar9 = *(char *)(in_ECX + 0x218);
          if (cVar9 != '\0') {
            uVar2 = *(undefined1 *)(in_ECX + 0x23c);
            *(undefined1 *)(in_ECX + 0x41) = uVar2;
            *(undefined1 *)(in_ECX + 0x3d) = uVar2;
            *(undefined1 *)(in_ECX + 0x39) = uVar2;
            *(undefined1 *)(in_ECX + 0x35) = uVar2;
          }
        }
        if (((*(float *)(in_ECX + 0x1c8) <= 0.0) || (*(float *)(in_ECX + 0x1cc) <= 0.0)) ||
           ((*(byte *)(in_ECX + 0x35) < 0x10 && (cVar9 != '\0')))) {
          *(undefined2 *)(in_ECX + 0x6c) = 0;
        }
        else {
          *(undefined2 *)(in_ECX + 0x6c) = 2;
        }
        cVar9 = '\x01' - *(char *)(in_ECX + 0x1f0);
        *(undefined1 *)(in_ECX + 0x23f) = 0;
        *(char *)(in_ECX + 0x1f0) = cVar9;
        *(undefined1 *)(in_ECX + 0x240) = 0;
        if (cVar9 == '\0') {
          *(undefined4 *)(in_ECX + 0x244) = 2;
          *(undefined4 *)(in_ECX + 0x1e4) = 0;
        }
        else {
          *(undefined4 *)(in_ECX + 0x244) = 3;
          *(undefined4 *)(in_ECX + 0x1e4) = 0;
        }
      }
      else {
        local_30 = (float)(int)fVar8;
        if ((int)fVar8 < 0) {
          local_30 = local_30 + 4.2949673e+09;
        }
        local_30 = local_30 / (float)(int)fVar7;
        if (*(char *)(in_ECX + 0x1f0) != '\0') {
          local_30 = 1.0 - local_30;
        }
        fVar11 = (float10)FUN_0045d9f0(local_30,(float)(int)*(short *)(in_ECX + 0x20c) * 0.01);
        fVar7 = (float)fVar11;
        cVar9 = FUN_0045e880();
        if (cVar9 == '\0') {
          local_20 = (float)(int)*(short *)(in_ECX + 0x1e8) * fVar7;
          local_24 = (float)(int)*(short *)(in_ECX + 0x1ea) * fVar7;
        }
        else {
          fVar11 = (float10)FUN_0045e5c0(fVar7);
          FUN_0045e5f0((float)fVar11);
          local_20 = fVar7;
        }
        local_20 = local_20 + 0.0;
        local_1c = local_24 + local_1c;
        fVar8 = local_30 * (float)(int)*(short *)(in_ECX + 0x20e);
        *(float *)(in_ECX + 0x1c0) = *(float *)(in_ECX + 0x21c) - fVar8 * 0.5;
        fVar7 = (float)(int)*(short *)(in_ECX + 0x210) * local_30;
        *(float *)(in_ECX + 0x1c4) = *(float *)(in_ECX + 0x220) - fVar7 * 0.5;
        *(float *)(in_ECX + 0x1c8) = *(float *)(in_ECX + 0x224) + fVar8;
        *(float *)(in_ECX + 0x1cc) = *(float *)(in_ECX + 0x228) + fVar7;
        *(float *)(in_ECX + 0x14) = *(float *)(in_ECX + 0x22c) - fVar8 * 0.5;
        *(float *)(in_ECX + 0x18) = *(float *)(in_ECX + 0x230) - fVar7 * 0.5;
        *(float *)(in_ECX + 0x1c) = *(float *)(in_ECX + 0x234) + fVar8;
        *(float *)(in_ECX + 0x20) = *(float *)(in_ECX + 0x238) + fVar7;
        if (*(char *)(in_ECX + 0x218) != '\0') {
          local_28._0_1_ =
               (undefined1)(int)ROUND((float)*(byte *)(in_ECX + 0x23c) * (1.0 - local_30));
          *(undefined1 *)(in_ECX + 0x41) = local_28._0_1_;
          *(undefined1 *)(in_ECX + 0x3d) = local_28._0_1_;
          *(undefined1 *)(in_ECX + 0x39) = local_28._0_1_;
          *(undefined1 *)(in_ECX + 0x35) = local_28._0_1_;
        }
        if (((*(float *)(in_ECX + 0x1c8) <= 0.0) || (*(float *)(in_ECX + 0x1cc) <= 0.0)) ||
           ((*(byte *)(in_ECX + 0x35) < 0x11 && (*(char *)(in_ECX + 0x218) != '\0')))) {
          *(undefined2 *)(in_ECX + 0x6c) = 0;
        }
        else {
          *(undefined2 *)(in_ECX + 0x6c) = 2;
        }
      }
    }
    break;
  case 2:
    if (*(char *)(in_ECX + 0x1f1) == '\0') {
      if (*(uint *)(in_ECX + 0x1fc) < uVar4) {
        *(undefined4 *)(in_ECX + 0x1e4) = 0;
        FUN_0045d650(0);
      }
    }
    else if (*(uint *)(in_ECX + 500) < uVar4) {
      *(undefined4 *)(in_ECX + 0x1e4) = 0;
      FUN_0045d650(0);
      *(undefined1 *)(in_ECX + 0x1f1) = 0;
    }
    break;
  case 3:
    if ((*(char *)(in_ECX + 0x23e) == '\0') || (*(uint *)(in_ECX + 0x254) < 4)) {
      local_28 = (float)(int)*(short *)(in_ECX + 0x1e8);
      local_24 = (float)(int)*(short *)(in_ECX + 0x1ea);
    }
    else {
      fVar11 = (float10)FUN_0045e5c0(0x3f800000);
      FUN_0045e5f0((float)fVar11);
    }
    local_20 = local_28 + 0.0;
    local_1c = local_24 + local_1c;
    if (*(uint *)(in_ECX + 0x1fc) < *(uint *)(in_ECX + 0x1e4)) {
      *(undefined4 *)(in_ECX + 0x1e4) = 0;
      FUN_0045d650(0);
    }
  }
  fVar7 = (*(float *)(in_ECX + 0x1d8) + local_20) - *(float *)(in_ECX + 0xc);
  *(float *)(in_ECX + 0x1d0) = fVar7;
  *(float *)(in_ECX + 0x1d4) = (*(float *)(in_ECX + 0x1dc) + local_1c) - *(float *)(in_ECX + 0x10);
  if (*(char *)(in_ECX + 0x23d) != '\0') {
    if (0.0 <= fVar7) {
      if (0.0 < fVar7) {
        puVar1 = (ushort *)(*(int *)(in_ECX + 0x2c) + 6);
        *puVar1 = *puVar1 & 0xff7f;
        *(undefined1 *)(in_ECX + 0x200) = 0;
        return;
      }
    }
    else {
      puVar1 = (ushort *)(*(int *)(in_ECX + 0x2c) + 6);
      *puVar1 = *puVar1 | 0x80;
    }
  }
  *(undefined1 *)(in_ECX + 0x200) = 0;
  return;
}

