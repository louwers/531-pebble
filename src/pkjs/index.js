var xhrRequest = function (url, type, callback) {
  var xhr = new XMLHttpRequest();
  xhr.onload = function () {
    callback(this.responseText);
  };
  xhr.open(type, url);
  xhr.send();
};

const url = "https://worldtimeapi.org/api/timezone/Europe/Berlin";

Pebble.addEventListener("ready", (e) => {
  console.log(url);
  xhrRequest(url, "GET", function (responseText) {
    console.log("got response", responseText);
  });
});
