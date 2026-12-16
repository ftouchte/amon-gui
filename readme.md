# Notes

I started the development of this software around January 2025. It was attended to assist me during the ALERT data taking that occurs from April 2025 to September 2025.

I use it to monitor the quality of the reconstruction for data recorded by the ALERT drift chamber. It offers a visual representation of physical events: recorded hits, background hits, hits belonging to a track.

The initial graphical representions evolved over the time to become to more complete analysis tool: event selection, hit selection, histogram, signal analyzers...

The code development starts in this repository [amon](https://github.com/ftouchte/amon/). It stands for AHDC monitoring. To separate the GUI from others analysis, I decided to create the current repository (amon-gui). 

The software is written in C++ because I like the programming language. I don't like Python.

# Dependencies

The code has been designed on Ubuntu-24.04

I'm still working on making this code more portable. For now, one has to do the installation by *hand*.

```shell
gtkmm-4.0
cairomm-1.16
ccdb # https://github.com/JeffersonLab/ccdb
root # hep framework developped at CERN
```

**This portion of code in the `src/Makefile` must be replaced to match your current installation of the HIPO utility for C++**

```
PATH2HIPO := /usr/local

HIPOCFLAGS  := -I$(PATH2HIPO)/hipo4 -I$(PATH2HIPO)/hipo4/chart   
HIPOLIBS    := -L$(PATH2HIPO)/hipo4/lib -lhipo4 
```


# Run

```shell
cd src/
make
./gui.exe
```

This will open a panel similar to [Event Viewer](./img/examples/event_all.png).

# Usage



1. Click on the button **hipo4** in the footer (at the bottom right of the figure) to select a HIPO file
    1. The user should use a file from the ALERT run period
    1. The following banks are mandatory: `AHDC::wf` and `AHDC::adc` (`AHDC::kftrack`, `AHDC::hits` are optional for now)
1. Navigate in the HIPO file
    1. Use button **next** to read the next event (each click increment the **Event Number** by 1)
    1. Use button **prev** to read one previous event (each click increment the **Event Number** by -1)
    1. If the one wants to study a specific event (for example, to compare two versions for the reconstruction on the same raw data), it is possible to enter the desire event number in the dedicated field. One need to click ENTER to update the event display. 
    1. The button **run** is used to skip events (it is equivalent to click the **next** button every 20 ms). It is useful to fill the histograms in the dedicated tab.
    1. The button **pause** cancels the effect of the button **run**.
    
1. Settings
    1. A click on the button **settings** opens the [settings panel](./img/examples/settings_panel.png)
    1. It allows the user to perform cuts on the waveforms to be displayed (for example, looking at signals within a given range of amplitude, times, and so on.)
    1. If no signals of a given event satisfy the selection cuts, the event display will be empty and the button **next** button is configured to skip such event.
    1. The cuts of the type of the waveforms should be activated before applying the raw cuts.
    1. The **Event filtering** section is dedicated to skip events that do not satisfy the selected flags. For example, the user could be only interested into events where a track has been reconstructed; the user could also require that the track has hits in all layers or in all superlayers
1. Others
    1. The button **restart histo** is useful for the **Hitograms** tab (obviously). The idea is that the user may want the update the selection cuts (discussed below) and refill the histograms using the button **run** without being forced to reset the whole GUI.
    1. The button **zpos** allows the user to rotate the detector. One of the specificity of the ALERT drift chamber is that it has stereo angles between the two ends of the detector. As the result, the disposition of the wires depends on the plane **z** orthogonal to the beamline.
    1. Use zpos button to rotate the detector
1. Tips
    1. It is possible to export as PDF most the drawings (plots of the signals and histograms). Just try to do **right-click** to see what action is proposed to you.
    1. In the **Event Viewer** tab, you can click on any wire to display its signal. If you do a right-click on the wire, it will find more options (save as PDF, show derivative...) 
    1. More interesting (according to me), it is possible to debug the event. One need to do a right-click anywhere in detector representation (but not on a wire); this will pop up a menu; one just need to select **Show bank content**. For people familiar with it, it display the content of the HIPO file similarly to the `hipo-utils`. See [event debug](./img/examples/event_debug.png).

## Event viewer tab
![event all](./img/examples/event_all.png)

## Waveforms Per Layer tab
![signals all](./img/examples/signals_per_layers.png)

## Histograms tab
![histograms](./img/examples/histograms.png)

## Settings
![panel](./img/examples/settings_panel.png)

## Event debug
![event debug](./img/examples/event_debug.png)



