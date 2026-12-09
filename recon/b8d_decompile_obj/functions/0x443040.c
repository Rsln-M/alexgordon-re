// rea decompile_all
// name: FUN_00443040
// address: 0x443040
// body: available
// range: 0x443040-0x443137 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00443040(void)

{
  undefined4 uVar1;
  int iVar2;
  int *in_ECX;
  
  FUN_004404f0();
  switch((char)in_ECX[0x93]) {
  case '\0':
    (**(code **)(*in_ECX + 0xc0))("f_fish","data\\objects\\fish\\fish.ini");
    uVar1 = 0x3f666666;
    break;
  case '\x01':
    (**(code **)(*in_ECX + 0xc0))("f_shark","data\\objects\\shark\\shark.ini");
    goto switchD_00443058_default;
  case '\x02':
    (**(code **)(*in_ECX + 0xc0))("f_bird","data\\objects\\fly_bird\\fly_bird.ini");
    goto switchD_00443058_default;
  case '\x03':
    (**(code **)(*in_ECX + 0xc0))("f_jump_fish","data\\objects\\fish\\jump_fish.ini");
    uVar1 = 0x3f800000;
    break;
  case '\x04':
    (**(code **)(*in_ECX + 0xc0))("f_kamkadze","data\\objects\\fly_bird\\kamikaze.ini");
    uVar1 = 0x3f266666;
    break;
  default:
    goto switchD_00443058_default;
  }
  FUN_00410000(uVar1);
switchD_00443058_default:
  FUN_0040e940(in_ECX);
  if (*(char *)(in_ECX[0xa1] + 0x130) == '\0') {
    in_ECX[0x9f] = 0;
    return;
  }
  iVar2 = FUN_004969f0(DAT_0062f24c,(char *)(in_ECX[0xa1] + 0x130));
  if (iVar2 == 0) {
    in_ECX[0x9f] = 0;
    return;
  }
  iVar2 = FUN_004967f0();
  in_ECX[0x9f] = iVar2;
  return;
}

