# Models
## Forklift body
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/forklift_preview.png" alt="Mecanum wheels combinations diagram">
    <p>The whole forklift</p>
</div>

We decided to go with MDF as the primary material for our forklift. It is quite cheap and easily modifiable, while we were prototyping we could quickly drill some new holes and so on.

### **Base**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/base_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Base of the forklift body</p>
</div>

We took the base from the [Arduino Mecanum Wheels Robot](https://howtomechatronics.com/projects/arduino-mecanum-wheels-robot/) project by [Dejan](https://howtomechatronics.com/author/howtom12_wp/) that we slightly adapted to use comb joints and have some more holes so that we can glue parts together and pass cables through it.

You can find the `.dxf` file for this at `Modeling/Body/base.dxf`

### **Side supports**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/side_supports_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Side supports of the forklift</p>
</div>

We designed some side supports to attach the two side shafts on which the forks are drilled. They are quite massive but it was giving a nice raw look to the forklift.

You can find the `.dxf` file for this at `Modeling/Body/side_supports.dxf`

### **Cap**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/cap_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Cap of the forklift</p>
</div>

Also using this comb joints technique, we added a cap that can easily be removed on top of the base platform. It gives a polished and refined aspect to our vehicle by hiding all the cables.

You can find the `.dxf` file for this at `Modeling/Body/cap.dxf`

### **Forks**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/forks_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Forks of the forklift</p>
</div>

Obviously, we also had to create the forks that are used to take the boxes. Our first try was a failure because it was too thin and couldn't lift anything without breaking. This final model works better but it still needs brackets to support at least two kilograms. We 3D-printed them because we couldn't get any metal one, but 10x10mm metal brackets are enough.

You can find the `.dxf` file for this at `Modeling/Body/forks.dxf`. You can also find the `.stl`file for the brackets at `Modeling/Body/bracket.stl`

### **Fixation panels**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/fixation_panels_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Fixation panels of the forklift</p>
</div>

Finally, we added some MDF fixation panels to attach our components such as the vertical stepper motor and the three shafts.

You can find the `.dxf` file for this at `Modeling/Body/fixation_panels.dxf`

### **Fixations**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/fixations_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Fixations for the forklift</p>
</div>

Along the way, we encountered small issues for which we had to design some small 3D-printed pieces
- To hold the two side shafts
- To hold the central screw shaft
- To attach the forks to the block bearings
- To keep the vertical end switch at the right position
- To avoid that the side shafts get out of the fixations when lifting up. Because our block bearings didn't slide perfectly smoothly along our shafts, we needed some caps to force them to stay inside the fixations
- To hold the ESP32-CAM against the forks as well as the horizontal end switch
  
You can find the `.stl` files for these pieces at `Modeling/Fixations/`

### **Cable management**
To keep our circuit clean and avoid short circuits because of floating components, we designed structures to cleanly manage our cables. 
- One that is used to wrap the cables around
- One to screw our PCB board to the base
- One to attach the ESP8266 to the base

However all of these pieces are very specific to our usecase so it may not suit perfectly your components.
  
You can find the `.stl` files for these pieces at `Modeling/Cable Management/`

### **Counterweight box**
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/counterweight_box_preview.png" alt="Mecanum wheels combinations diagram">
    <p>Counterweight box of the forklift</p>
</div>

Any forklift needs some counterweight at the back of it to balance with the weight it is carrying. To do so, we opted for a 3D-printed box with round edges so that nothing gets stuck in them. You can then fill it with whatever you want, rocks or sand for example.

You can find the `.stl` files for this at `Modeling/Body/counterweight_box.stl`

### Mecanum wheels
<div style="
    display: flex;
    justify-content: center;
    align-items: center;
    flex-direction: column;
">
    <img src="images/mecanum_wheels_diagram.png" alt="Mecanum wheels combinations diagram">
    <p>Mecanum wheels combinations diagram (<a href="https://www.researchgate.net/figure/Fig-5-Top-view-of-turning-principle-of-Mecanum-wheel_fig2_307868549">source</a>)</p>
</div>

Mecanum wheels allow you to move sideways, turn in place as well as go diagonally with only 4 independent wheels. By turning the wheels with a specific combination of directions, you can achieve the desired effect.

We used the [Arduino Mecanum Wheels Robot](https://howtomechatronics.com/projects/arduino-mecanum-wheels-robot/) project as a basis for our wheels. You can either download the `.stl` files from his tutorial or you can find them under `Modeling/Wheels`. Pay attention to print two right wheels and two left wheels. For more details about the mounting of these wheels, you can check [Dejan's tutorial](https://howtomechatronics.com/projects/arduino-mecanum-wheels-robot/).


> Note that we had to slightly modify the outer part of the wheels because we did not have any M3 bolts that were 45mm long, only 40mm.

## Hardware

### Forks
### Base platform

## Software
### QR code recognition
### Navigation