

unit_w = 110;
unit_h = 75;


module unit(angle = 0){
    //translate to 0,0
    translate([unit_w/2,0,0])
    
    // translate to y=0, and rotate
    rotate([angle,0,0])
    translate([0,unit_w/2,-1.6])
    
    difference(){
        centerCube(unit_w,unit_w,unit_h);
        centerCube(unit_w-10,unit_w-10,unit_h,5);
    }
}

module centerCube(x,y,z,vOff= 0){
    translate([0,0,-(z/2)+vOff])
        cube([x,y,z],center=true);
}



a0 = 10;
a1 = 45;
a2 = 80;
// intersection points
y1 = unit_w * cos(a0);
z1 = unit_w * sin(a0);
y2 = y1 + unit_w * cos(a1);
z2 = z1 + unit_w * sin(a1);

module cluster(){
unit(a0);
translate([0,y1,z1])
unit(a1);
translate([0,y2,z2])
unit(a2);
}
cluster();
translate([unit_w,0,0])cluster();
translate([unit_w*2,0,0])cluster();
translate([unit_w*3,0,0])cluster();

