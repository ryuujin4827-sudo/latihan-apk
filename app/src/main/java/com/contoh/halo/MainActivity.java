package com.contoh.halo;
import android.app.Activity;
import android.os.Bundle;
import android.widget.TextView;
public class MainActivity extends Activity {
  @Override protected void onCreate(Bundle b) {
    super.onCreate(b);
    TextView t = new TextView(this);
    t.setText("Halo, ini APK pertamaku!");
    t.setTextSize(24);
    setContentView(t);
  }
}
