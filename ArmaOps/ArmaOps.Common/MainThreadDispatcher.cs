using System;

namespace ArmaOps.Common
{
    public interface IMainThreadDispatcher
    {
        void BeginInvoke(Action action);
    }
}
