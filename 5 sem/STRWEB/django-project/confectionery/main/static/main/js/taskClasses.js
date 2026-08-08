class Subscriber {
    constructor(operator, phoneNumber) {
      this.operator = operator;
      this.phoneNumber = phoneNumber;
      this.calls = 0;
      this.duration = 0;
    }
  
    setOperator(operator) { this.operator = operator; }
    setPhoneNumber(phoneNumber) { this.phoneNumber = phoneNumber; }
    setCalls(calls) { this.calls = calls; }
    setDuration(duration) { this.duration = duration; }
    getOperator() { return this.operator; }
    getPhoneNumber() { return this.phoneNumber; }
    getCalls() { return this.calls; }
    getDuration() { return this.duration; }
  }
  
  // Класс-наследник
  class SubscriberExtended extends Subscriber {
    constructor(operator, phoneNumber, calls, duration) {
      super(operator, phoneNumber);
      this.calls = calls;
      this.duration = duration;
    }
  
    addSubscriber(operator, phoneNumber, calls, duration) {
      subscribers.push(new SubscriberExtended(operator, phoneNumber, calls, duration));
    }
  
    showSubscribers() {
      const list = document.getElementById("subscribersList");
      list.innerHTML = '';
      subscribers.forEach((subscriber) => {
        list.innerHTML += `<p>${subscriber.getOperator()} - ${subscriber.getPhoneNumber()} - ${subscriber.getCalls()} звонков, ${subscriber.getDuration()} минут</p>`;
      });
    }
  
    showResults() {
      const maxCalls = Math.max(...subscribers.map(s => s.getCalls()));
      const filtered = subscribers.filter(s => s.getCalls() === maxCalls);
      const minAvgDuration = Math.min(...filtered.map(s => s.getDuration() / s.getCalls()));
      const result = filtered.find(s => s.getDuration() / s.getCalls() === minAvgDuration);
      
      document.getElementById("result").innerHTML = result ? 
        `<p>Абонент с минимальной средней продолжительностью и максимальным числом звонков: ${result.getPhoneNumber()}</p>` : 
        '<p>Нет абонентов для отображения результата</p>';
    }
  }

  const subscribers = [];
  
  function addSubscriber() {
    const operator = document.getElementById("operator").value;
    const phoneNumber = document.getElementById("phoneNumber").value;
    const calls = parseInt(document.getElementById("calls").value, 10);
    const duration = parseInt(document.getElementById("duration").value, 10);
  
    const subscriber = new SubscriberExtended(operator, phoneNumber, calls, duration);
    subscriber.addSubscriber(operator, phoneNumber, calls, duration);
    subscriber.showSubscribers();
    subscriber.showResults();
  }