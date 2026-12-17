internal B32
UI_Button_(String8 key)
{
  UI_Key key_hash = UI_KeyFromString(UI_KeyZero(), key);
  
  U64 slot_idx = key_hash.u64[1]%ui_state->box_table_size;
  
  UI_BoxSlot slot = ui_state->box_table[slot_idx];
  
}

