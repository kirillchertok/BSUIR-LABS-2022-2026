function Subscriber(operator, phoneNumber) {
    this.operator = operator;
    this.phoneNumber = phoneNumber;
    this.calls = 0;
    this.duration = 0;
  }
  
  Subscriber.prototype.setOperator = function(operator) { this.operator = operator; };
  Subscriber.prototype.setPhoneNumber = function(phoneNumber) { this.phoneNumber = phoneNumber; };
  Subscriber.prototype.setCalls = function(calls) { this.calls = calls; };
  Subscriber.prototype.setDuration = function(duration) { this.duration = duration; };
  Subscriber.prototype.getOperator = function() { return this.operator; };
  Subscriber.prototype.getPhoneNumber = function() { return this.phoneNumber; };
  Subscriber.prototype.getCalls = function() { return this.calls; };
  Subscriber.prototype.getDuration = function() { return this.duration; };
  
  function SubscriberExtended(operator, phoneNumber, calls, duration) {
    Subscriber.call(this, operator, phoneNumber);
    this.setCalls(calls);
    this.setDuration(duration);
  }
  
  SubscriberExtended.prototype = Object.create(Subscriber.prototype);
  SubscriberExtended.prototype.constructor = SubscriberExtended;
  
  SubscriberExtended.prototype.addSubscriber = function(operator, phoneNumber, calls, duration) {
    subscribers.push(new SubscriberExtended(operator, phoneNumber, calls, duration));
  };
  
  SubscriberExtended.prototype.showSubscribers = function() {
    const list = document.getElementById("subscribersList");
    list.innerHTML = '';
    subscribers.forEach((subscriber) => {
      list.innerHTML += `<p>${subscriber.getOperator()} - ${subscriber.getPhoneNumber()} - ${subscriber.getCalls()} звонков, ${subscriber.getDuration()} минут</p>`;
    });
  };
  
  SubscriberExtended.prototype.showResults = function() {
    const maxCalls = Math.max(...subscribers.map(s => s.getCalls()));
    const filtered = subscribers.filter(s => s.getCalls() === maxCalls);
    const minAvgDuration = Math.min(...filtered.map(s => s.getDuration() / s.getCalls()));
    const result = filtered.find(s => s.getDuration() / s.getCalls() === minAvgDuration);
    
    document.getElementById("result").innerHTML = result ? 
      `<p>Абонент с минимальной средней продолжительностью и максимальным числом звонков: ${result.getPhoneNumber()}</p>` : 
      '<p>Нет абонентов для отображения результата</p>';
  };
  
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

  