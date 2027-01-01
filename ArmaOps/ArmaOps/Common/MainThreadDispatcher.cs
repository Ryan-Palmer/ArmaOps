using Android.OS;
using ArmaOps.Common;
using System;
#nullable enable

namespace ArmaOps.Droid.Common
{
    [Preserve(AllMembers = true)]
    public class MainThreadDispatcher : IMainThreadDispatcher
    {
        public void BeginInvoke(Action action)
        {
            if (Looper.MyLooper() == Looper.MainLooper)
                action();
            else
                new Handler(Looper.MainLooper!).Post(action);
        }
    }
}
