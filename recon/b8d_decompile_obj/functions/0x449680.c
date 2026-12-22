// rea decompile_all
// name: FUN_00449680
// address: 0x449680
// body: available
// range: 0x449680-0x449866 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00449680(void)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  uint uVar5;
  char cVar6;
  int in_ECX;
  float10 fVar7;
  float10 fVar8;
  float local_10;
  float local_c;
  
  *(int *)(in_ECX + 0x28c) = *(int *)(in_ECX + 0x28c) + 10;
  uVar5 = *(uint *)(in_ECX + 0x28c);
  switch(*(undefined4 *)(in_ECX + 0x288)) {
  case 0:
    uVar1 = *(uint *)(in_ECX + 0x2c4);
    goto LAB_004496b7;
  case 1:
    uVar1 = *(uint *)(in_ECX + 0x29c);
LAB_004496b7:
    if (uVar1 < uVar5) {
      FUN_00449310(in_ECX);
      if (0 < *(int *)(in_ECX + 0x2a0)) {
        FUN_004498f0();
        return;
      }
LAB_0044970d:
      *(undefined4 *)(in_ECX + 0x288) = 3;
      *(undefined4 *)(in_ECX + 0x28c) = 0;
      return;
    }
    break;
  case 2:
    if (uVar5 <= *(uint *)(in_ECX + 0x2a0)) {
      if (*(int *)(in_ECX + 0x2cc) == 0) {
        return;
      }
      FUN_0043e3b0();
      return;
    }
    if (*(int *)(in_ECX + 0x2cc) != 0) {
      FUN_0043e3b0();
    }
    goto LAB_0044970d;
  case 3:
    cVar6 = FUN_00449570();
    if (cVar6 != '\0') {
      if (0 < *(int *)(in_ECX + 0x2a4)) {
        *(undefined4 *)(in_ECX + 0x288) = 4;
        *(undefined4 *)(in_ECX + 0x28c) = 0;
        FUN_004086f0(in_ECX + 0x1e4,0x3f800000);
        return;
      }
LAB_004497b3:
      FUN_004499e0();
      return;
    }
    break;
  case 4:
    if (*(uint *)(in_ECX + 0x2a4) <= uVar5) goto LAB_004497b3;
    if (*(int *)(in_ECX + 0x2cc) != 0) {
      fVar7 = (float10)FUN_0040b810((float)(int)*(short *)(in_ECX + 0x294));
      fVar2 = *(float *)(in_ECX + 0x1c0);
      fVar3 = *(float *)(in_ECX + 0xc);
      fVar4 = *(float *)(in_ECX + 0x1c8);
      fVar8 = (float10)FUN_0040b810((float)(int)*(short *)(in_ECX + 0x296));
      local_c = (float)((float10)*(float *)(in_ECX + 0x1cc) * (float10)0.5 +
                        (float10)*(float *)(in_ECX + 0x1c4) + (float10)*(float *)(in_ECX + 0x10) +
                       fVar8);
      local_10 = (float)((float10)fVar4 * (float10)0.5 + (float10)fVar2 + (float10)fVar3 + fVar7);
      (**(code **)(**(int **)(in_ECX + 0x2cc) + 0x78))(&local_10);
    }
  }
  return;
}

