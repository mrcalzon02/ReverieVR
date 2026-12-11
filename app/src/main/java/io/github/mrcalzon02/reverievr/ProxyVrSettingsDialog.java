package io.github.mrcalzon02.reverievr;

import android.app.Activity;
import android.app.AlertDialog;
import android.widget.CheckBox;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;

/** Stage A configuration only; separate from stereo preferences. */
final class ProxyVrSettingsDialog {
    private ProxyVrSettingsDialog() {}

    private static final class Range {
        private final SeekBar slider;
        private final int minimum;
        Range(Activity activity, LinearLayout parent, String name, String unit,
              int min, int max, double initial) {
            minimum=min;
            TextView label=new TextView(activity);
            parent.addView(label);
            slider=new SeekBar(activity);
            slider.setMax(max-min);
            slider.setContentDescription(name);
            parent.addView(slider);
            slider.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
                @Override public void onProgressChanged(SeekBar s,int progress,boolean user) {
                    label.setText(name+": "+(minimum+progress)+unit);
                }
                @Override public void onStartTrackingTouch(SeekBar s) {}
                @Override public void onStopTrackingTouch(SeekBar s) {}
            });
            set(initial);
            label.setText(name+": "+value()+unit);
        }
        int value() { return minimum+slider.getProgress(); }
        void set(double value) { slider.setProgress((int)Math.round(value)-minimum); }
    }

    static void show(Activity activity, UiFeedback feedback) {
        ProxyVrSettingsStore store=new ProxyVrSettingsStore(activity);
        ProxyVrSettings prior=store.load();
        ScrollView scroll=new ScrollView(activity);
        LinearLayout content=new LinearLayout(activity);
        content.setOrientation(LinearLayout.VERTICAL);
        int pad=(int)(16*activity.getResources().getDisplayMetrics().density+.5f);
        content.setPadding(pad,pad,pad,pad);
        scroll.addView(content);

        TextView intro=new TextView(activity);
        intro.setText("Projection-only settings. Applied when entering ProxyVR; headset settings are unchanged.");
        content.addView(intro);
        CheckBox enabled=new CheckBox(activity);
        enabled.setText("Incremental edge scrolling"); enabled.setChecked(prior.edge.enabled);
        content.addView(enabled);
        Range edge=new Range(activity,content,"Edge band","%",5,30,prior.edge.edgePercent);
        Range yaw=new Range(activity,content,"Horizontal rotation"," deg/s",0,90,prior.edge.yawRate);
        Range pitch=new Range(activity,content,"Vertical rotation"," deg/s",0,90,prior.edge.pitchRate);
        Range combined=new Range(activity,content,"Combined speed limit"," deg/s",0,90,prior.edge.combinedRate);
        Range limit=new Range(activity,content,"Maximum up/down angle"," deg",0,89,prior.edge.pitchLimit);
        Range fov=new Range(activity,content,"Vertical field of view"," deg",30,100,prior.verticalFov);
        CheckBox invert=new CheckBox(activity);
        invert.setText("Invert vertical edge scrolling"); invert.setChecked(prior.edge.invertVertical);
        content.addView(invert);
        TextView error=new TextView(activity);
        content.addView(error);

        AlertDialog dialog=new AlertDialog.Builder(activity)
            .setTitle(R.string.proxy_vr_settings).setView(scroll)
            .setPositiveButton("Save",null).setNegativeButton(android.R.string.cancel,null)
            .setNeutralButton("Defaults",null).create();
        dialog.setOnShowListener(ignored->{
            dialog.getButton(AlertDialog.BUTTON_NEUTRAL).setOnClickListener(view->{
                ProxyVrSettings d=ProxyVrSettings.defaults();
                enabled.setChecked(d.edge.enabled); invert.setChecked(d.edge.invertVertical);
                edge.set(d.edge.edgePercent); yaw.set(d.edge.yawRate);
                pitch.set(d.edge.pitchRate); combined.set(d.edge.combinedRate);
                limit.set(d.edge.pitchLimit); fov.set(d.verticalFov);
                error.setText(""); feedback.activation();
            });
            dialog.getButton(AlertDialog.BUTTON_POSITIVE).setOnClickListener(view->{
                ProxyVrSettings selected=new ProxyVrSettings(new ProxyVrEdgeScrollPolicy.Settings(
                    enabled.isChecked(),edge.value(),yaw.value(),pitch.value(),combined.value(),
                    limit.value(),invert.isChecked()),fov.value(),prior.ceiling);
                if (!store.save(selected)) {
                    error.setText("Settings could not be saved. Retry.");
                    feedback.failure();
                    return;
                }
                feedback.activation(); dialog.dismiss();
            });
        });
        dialog.show();
    }
}
