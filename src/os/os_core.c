internal OS_Handle
OS_HandleZero(void)
{
  OS_Handle handle = {0};
  return handle;
}


internal B32 
OS_HandleMatch(OS_Handle a, OS_Handle b)
{
  return a.u64[0] == b.u64[0];
}



//~ Event Helpers
internal B32
OS_KeyPress(OS_EventList *events, OS_Handle window, OS_Key key, OS_Modifiers mods)
{
  B32 result = 0;
  
  for EachNode(evt_n, OS_Event, events->first)
  {
    if (evt_n->key == key && evt_n->kind == OS_EventKind_Press)
    {
      result = 1;
      break;
    }
  }
  
  return result;
}

internal B32
OS_KeyRelease(OS_EventList *events, OS_Handle window, OS_Key key, OS_Modifiers mods)
{
  B32 result = 0;
  
  for EachNode(evt_n, OS_Event, events->first)
  {
    if (evt_n->key == key && evt_n->kind == OS_EventKind_Release)
    {
      result = 1;
      break;
    }
  }
  
  return result;
}