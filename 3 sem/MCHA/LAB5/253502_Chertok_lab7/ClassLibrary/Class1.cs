using System.Diagnostics;

namespace ClassLibrary
{
    public class IntergarlCalc
    {
        public static Semaphore semaphore = new Semaphore(2, 2);
        public delegate double Function(double x);
        private Function function;

        public delegate void MsgDelegate(double x);
        public event MsgDelegate? ProcentEvent;
        public event MsgDelegate? EndEvent;
        public event MsgDelegate? TimeEvent;
        public double High {  get; set; }
        public double Low { get; set; }
        public double Step { get; set; }
        public IntergarlCalc()
        {
            this.function = Math.Sin;
            High = 1;
            Low = 0;
            Step = 0.00000001;
        }
        public void SetFunction(Function function)
        {
            this.function = function;
        }
        public void Integrate()
        {
            semaphore.WaitOne();
            double resault = 0;
            var time = Stopwatch.StartNew();
            double DelayNum1 = 1;
            double DelayNum2 = 2;
            double CompleteProcess = 0;
            for(double i = Low; i <= High; i+= Step)
            {
                resault += function(i) * Step;
                if (CompleteProcess + 0.1 < (i - Low) / (High - Low) * 100)
                {
                    CompleteProcess = (i - Low) / (High - Low) * 100;
                    ProcentEvent?.Invoke(CompleteProcess);
                }
                //for (double j = 0; j <= 100; j++)
                //{
                //    DelayNum1 *= DelayNum2;
                //}
            }
            time.Stop();
            TimeEvent?.Invoke(time.ElapsedMilliseconds);
            EndEvent?.Invoke(resault);
            semaphore.Release();
        }
    }
}