(function () {
  var KEY = "SuperSecretKey";
  var CT_HEX = "d9f669e37e14f95bff47d1a3450bf73cc23fb6300f8f5a91dad2db03fbb12ed3fda34e292b2fd5adfc8eefcbcc167939faad9f4dfd85d90ef07a";
  var EXPECTED_LEN = 58;

  function strToBytes(s) {
    var a = new Array(s.length);
    for (var i = 0; i < s.length; i++) a[i] = s.charCodeAt(i) & 0xFF;
    return a;
  }
  function bytesToHex(b) {
    var h = "";
    for (var i = 0; i < b.length; i++) {
      var x = b[i] & 0xFF;
      h += ((x >>> 4).toString(16)) + ((x & 15).toString(16));
    }
    return h;
  }
  function rc4Bytes(keyStr, dataBytes) {
    var S = [], i, j = 0, out = new Array(dataBytes.length);
    for (i = 0; i < 256; i++) S[i] = i;
    for (i = 0; i < 256; i++) {
      j = (j + S[i] + keyStr.charCodeAt(i % keyStr.length)) & 255;
      var t = S[i]; S[i] = S[j]; S[j] = t;
    }
    i = 0; j = 0;
    for (var n = 0; n < dataBytes.length; n++) {
      i = (i + 1) & 255;
      j = (j + S[i]) & 255;
      var t2 = S[i]; S[i] = S[j]; S[j] = t2;
      var K = S[(S[i] + S[j]) & 255];
      out[n] = dataBytes[n] ^ K;
    }
    return out;
  }

  var ans = app.response({
    cTitle: "PDF",
    cQuestion: "Enter the flag:",
    bPassword: false
  });
  if (ans == null) return;

  if (ans.length !== EXPECTED_LEN) {
    app.alert({ cMsg: "Wrong flag!", nIcon: 0, nType: 0, cTitle: "PDF" }); 
    return;
  }

  var ctGivenHex = bytesToHex(rc4Bytes(KEY, strToBytes(ans)));
  if (ctGivenHex === CT_HEX) {
    app.alert({ cMsg: "Correct flag!", nIcon: 3, nType: 0, cTitle: "PDF" }); 
  } else {
    app.alert({ cMsg: "Wrong flag!", nIcon: 0, nType: 0, cTitle: "PDF" });   
  }
})();