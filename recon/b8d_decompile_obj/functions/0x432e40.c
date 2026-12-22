// rea decompile_all
// name: FUN_00432e40
// address: 0x432e40
// body: available
// range: 0x432e40-0x43316c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00432e40(void)

{
  float fVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  int in_ECX;
  float local_10;
  float local_c;
  
  *(int *)(in_ECX + 0x1fc) = *(int *)(in_ECX + 0x1fc) + 10;
  if ((*(float *)(in_ECX + 0x1d8) == 0.0) && (*(float *)(in_ECX + 0x1dc) == 0.0)) {
    return;
  }
  local_10 = 0.0;
  local_c = 0.0;
  iVar2 = *(int *)(*(int *)(*(int *)(in_ECX + 0x70) + 0x170) + 0x5c);
  if (iVar2 != 0) {
    fVar1 = *(float *)(iVar2 + 0x1c0) + *(float *)(iVar2 + 0xc);
    fVar3 = *(float *)(in_ECX + 0x14) + *(float *)(in_ECX + 0xc);
    if ((NAN(fVar3) || NAN(fVar1)) || fVar3 < fVar1 == (fVar3 == fVar1)) {
      if (fVar3 < *(float *)(iVar2 + 0x1c8) + fVar1) goto LAB_0043303f;
    }
    else if (fVar1 < *(float *)(in_ECX + 0x1c) + fVar3) {
LAB_0043303f:
      fVar5 = *(float *)(iVar2 + 0x1c4) + *(float *)(iVar2 + 0x10);
      fVar4 = *(float *)(in_ECX + 0x18) + *(float *)(in_ECX + 0x10);
      if ((NAN(fVar4) || NAN(fVar5)) || fVar4 < fVar5 == (fVar4 == fVar5)) {
        if (fVar4 < *(float *)(iVar2 + 0x1cc) + fVar5) goto LAB_004330a5;
      }
      else if (fVar5 < *(float *)(in_ECX + 0x20) + fVar4) {
LAB_004330a5:
        local_10 = *(float *)(in_ECX + 0x1e0) * *(float *)(iVar2 + 0x1d0) + 0.0;
        local_c = *(float *)(in_ECX + 0x1e0) * *(float *)(iVar2 + 0x1d4) + 0.0;
        if (*(float *)(in_ECX + 0x1c) * 0.5 + fVar3 <= *(float *)(iVar2 + 0x1c8) * 0.5 + fVar1) {
          local_10 = local_10 - *(float *)(in_ECX + 0x1e4);
        }
        else {
          local_10 = local_10 + *(float *)(in_ECX + 0x1e4);
        }
        if (*(float *)(in_ECX + 0x20) * 0.5 + fVar4 <= fVar5 + *(float *)(iVar2 + 0x1cc) * 0.5) {
          local_c = local_c - *(float *)(in_ECX + 0x1e4);
        }
        else {
          local_c = local_c + *(float *)(in_ECX + 0x1e4);
        }
      }
    }
  }
  *(float *)(in_ECX + 0x1e8) =
       *(float *)(in_ECX + 0x1e8) +
       *(float *)(in_ECX + 500) *
       (local_10 - *(float *)(in_ECX + 0x1f0) * *(float *)(in_ECX + 0x1c4));
  *(float *)(in_ECX + 0x1ec) =
       *(float *)(in_ECX + 0x1ec) +
       *(float *)(in_ECX + 500) *
       (local_c - *(float *)(in_ECX + 0x1f0) * *(float *)(in_ECX + 0x1c8));
  *(float *)(in_ECX + 0x1c4) = *(float *)(in_ECX + 0x1e8) + *(float *)(in_ECX + 0x1c4);
  *(float *)(in_ECX + 0x1c8) = *(float *)(in_ECX + 0x1ec) + *(float *)(in_ECX + 0x1c8);
  *(float *)(in_ECX + 0x1e8) = *(float *)(in_ECX + 0x1f8) * *(float *)(in_ECX + 0x1e8);
  *(float *)(in_ECX + 0x1ec) = *(float *)(in_ECX + 0x1f8) * *(float *)(in_ECX + 0x1ec);
  fVar1 = -*(float *)(in_ECX + 0x1d8);
  if (fVar1 <= *(float *)(in_ECX + 0x1c4)) {
    if (*(float *)(in_ECX + 0x1c4) <= *(float *)(in_ECX + 0x1d8)) goto LAB_00432fd4;
    fVar1 = *(float *)(in_ECX + 0x1d8);
  }
  *(float *)(in_ECX + 0x1c4) = fVar1;
LAB_00432fd4:
  fVar1 = -*(float *)(in_ECX + 0x1dc);
  if (fVar1 <= *(float *)(in_ECX + 0x1c8)) {
    if (*(float *)(in_ECX + 0x1c8) <= *(float *)(in_ECX + 0x1dc)) {
      return;
    }
    fVar1 = *(float *)(in_ECX + 0x1dc);
  }
  *(float *)(in_ECX + 0x1c8) = fVar1;
  return;
}

