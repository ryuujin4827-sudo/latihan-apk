package com.contoh.halo;
import android.app.Activity;
import android.os.Bundle;
import android.widget.TextView;
public class MainActivity extends Activity {
  static { System.loadLibrary("halo"); }
  public native String pesanDariC();
  @Override protected void onCreate(Bundle b) {
    super.onCreate(b);
    TextView t = new TextView(this);
    t.setText(pesanDariC());
    t.setTextSize(24);
    setContentView(t);
  }
}
