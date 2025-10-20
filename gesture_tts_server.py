from flask import Flask, request
from gtts import gTTS
import pygame
import tempfile
import threading
import os

app = Flask(__name__)
pygame.mixer.init()

gesture_map = {
    "M1G1": "Hello there!",
    "M1G2": "Good morning!",
    "M1G3": "Goodbye!",
    "M2G1": "Yes!",
    "M2G2": "No!",
    "M2G3": "Maybe!",
    "M3G1": "Help!",
    "M3G2": "Call for help!",
    "M3G3": "Emergency! Please assist!"
}

def speak_text(text):
    """Convert text to speech and play audio on Windows safely."""
    try:
        tts = gTTS(text=text, lang='en')
        # Use delete=False for Windows
        with tempfile.NamedTemporaryFile(delete=False, suffix=".mp3") as fp:
            temp_file = fp.name
        tts.save(temp_file)
        pygame.mixer.music.load(temp_file)
        pygame.mixer.music.play()
        while pygame.mixer.music.get_busy():
            pygame.time.wait(100)
        os.remove(temp_file)  # manually delete after playback
    except Exception as e:
        print("Error speaking:", e)

@app.route("/speak")
def speak():
    code = request.args.get("code")
    text = gesture_map.get(code)
    if text:
        threading.Thread(target=speak_text, args=(text,), daemon=True).start()
        return f"Queued: {text}", 200
    return "Invalid code", 400

if __name__ == "__main__":
    print("Flask TTS server running...")
    app.run(host="0.0.0.0", port=5000)

