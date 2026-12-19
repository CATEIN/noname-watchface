var Clay = require('@rebble/clay');
var clayConfig = require('./config');

// Clay registers its own handlers for opening and closing the settings page.
new Clay(clayConfig);

// ---- The song playing on the phone, from the music plugin ------------------
// Pebble's plugins serve "music/track" with title, artist and playing. Built
// in on Android; elsewhere the subscription reports an error and the watch
// keeps showing the usual product name.

var MAX_CHARS = 60;
var lastSent = null;

function textOf(prop) {
  if (!prop) return '';
  var shape = prop.longText || prop.shortText;
  return shape && shape.text ? String(shape.text) : '';
}

function clip(s) {
  return s.length > MAX_CHARS ? s.slice(0, MAX_CHARS - 1) + '\u2026' : s;
}

function sendSong(title, artist, playing) {
  var key = title + '\u0000' + artist + '\u0000' + playing;
  if (key === lastSent) return;
  lastSent = key;
  Pebble.sendAppMessage(
    { SongTitle: clip(title), SongArtist: clip(artist), SongPlaying: playing ? 1 : 0 },
    function () {},
    function () { lastSent = null; }   // try again with the next update
  );
}

function watchMusic() {
  if (typeof Pebble.subscribeToSource !== 'function') {
    console.log('This phone app has no plugins; no song names.');
    return;
  }
  try {
    Pebble.subscribeToSource({
      category: 'music',
      item: 'track',
      properties: ['title', 'artist', 'playing'],
      onData: function (update) {
        var track = update && update.instances && update.instances[0];
        var p = (track && track.properties) || {};
        var title = textOf(p.title);
        var playing = p.playing && p.playing.boolean ? !!p.playing.boolean.value : !!title;
        sendSong(title, textOf(p.artist), playing);
      },
      onError: function (err) {
        console.log('Music unavailable: ' + err.code + ' ' + err.message);
      }
    });
  } catch (e) {
    console.log('Could not watch music: ' + e);
  }
}

Pebble.addEventListener('ready', watchMusic);
