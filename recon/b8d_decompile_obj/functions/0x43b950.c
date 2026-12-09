// rea decompile_all
// name: FUN_0043b950
// address: 0x43b950
// body: available
// range: 0x43b950-0x43ba5c inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: bd30f670777314b7c04bf712ce8028ecc40bb3ccb5e281e3e225c111922719e9
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra read request stops only that request when Ghidra answers it within 2000 ms, as a decompilation does (REA_GHIDRA_CANCEL_GRACE_MS, default). Cancelling an active edit (annotate_native_function, define_native_data_types, set_address_name, set_addresses_names), or a read Ghidra does not answer in time, terminates the ephemeral database and discards session annotations; the selected target remains open and the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0043b950(void)

{
  int iVar1;
  int *in_ECX;
  char *pcVar2;
  char *pcVar3;
  
  FUN_004404f0();
  *(undefined2 *)(in_ECX + 0x1b) = 4;
  *(undefined2 *)(in_ECX + 0x86) = 0x400;
  *(undefined2 *)((int)in_ECX + 0x21a) = 0;
  switch((char)in_ECX[0x93]) {
  case '\0':
    pcVar3 = "DATA\\OBJECTS\\RIDE_BOMB\\ride_bomb.ini";
    pcVar2 = "b_bombbird";
    break;
  case '\x01':
    pcVar3 = "DATA\\OBJECTS\\RIDE_BOMB\\ride_bird.ini";
    pcVar2 = "b_bird";
    break;
  case '\x02':
    (**(code **)(*in_ECX + 0xc0))("b_fish","DATA\\OBJECTS\\FISH\\ride_fish.ini");
    FUN_00410000(0x3f666666);
    goto switchD_0043b97d_default;
  case '\x03':
    pcVar3 = "DATA\\OBJECTS\\SHARK\\ride_shark.ini";
    pcVar2 = "b_shark";
    break;
  default:
    goto switchD_0043b97d_default;
  }
  (**(code **)(*in_ECX + 0xc0))(pcVar2,pcVar3);
switchD_0043b97d_default:
  FUN_0040e940(in_ECX);
  if (*(char *)(in_ECX[0x9c] + 0xe8) == '\0') {
    in_ECX[0x9a] = 0;
  }
  else {
    iVar1 = FUN_004969f0(DAT_0062f24c,(char *)(in_ECX[0x9c] + 0xe8));
    if (iVar1 == 0) {
      in_ECX[0x9a] = 0;
    }
    else {
      iVar1 = FUN_004967f0();
      in_ECX[0x9a] = iVar1;
    }
  }
  *(undefined1 *)(in_ECX + 0x95) = 0;
  *(undefined1 *)((int)in_ECX + 0x255) = 1;
  *(undefined2 *)((int)in_ECX + 0x1e2) = 0;
  if ((short)in_ECX[0x8a] < 1) {
    in_ECX[0x96] = -0x40800000;
    return;
  }
  in_ECX[0x96] = 0x3f800000;
  return;
}

