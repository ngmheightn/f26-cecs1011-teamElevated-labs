# Lab 2 – SHAPE: Explore and Design

- Team name: Elevated
- Members' GitHub usernames:ngmheightn, hung0109ie-arch, HuynhNgocDangKhoaCECS, Quanmapne

## Classroom record

### 1. Explore CAD and the printing process

Answer each question in one or two sentences and identify the source you used.

1. What does the CAD application do, what does the slicer do, and what does the printer do?

- A CAD application is used to create and modify 3D models, a slicer converts these models into printing instructions (G-code), and a 3D printer follows those instructions to produce the physical object layer by layer.
(Source: https://help.prusa3d.com/article/first-print-with-prusaslicer_1753)
2. For an initial sensor bracket, what advantage or limitation of PLA and PETG would affect your material choice?
  
- PLA is easier to print and suitable for initial prototypes, but it has lower heat resistance. PETG offers better heat resistance and toughness, making it more suitable for a sensor bracket exposed to higher temperatures or outdoor conditions.
(Source:https://help.prusa3d.com/materials)
3. Which dimensions would you check to confirm that a part fits its component and the printer's build space? Why should you check an imported STL's size and units?

- I would check the part's length, width, height, mounting-hole diameter, and spacing to ensure it fits both the component and the printer's build volume. Imported STL files should be checked because STL does not specify units, so incorrect unit interpretation can cause scaling errors.
(Source: https://www.autodesk.com/solutions/stl-file-format)
4. Which file would you keep for future dimension changes, and when would STEP be useful?

- I would keep the native CAD file (such as .SLDPRT) because it preserves editable features and dimensions for future modifications. STEP is useful for sharing 3D models between different CAD applications while preserving their geometry.
(Source: https://help.solidworks.com/)
5. How could print orientation affect the need for temporary supports? Describe one example.

- Print orientation affects the number of overhanging features that require temporary supports during printing. For example, printing an L-shaped bracket with its largest flat surface on the print bed can reduce unsupported overhangs and the need for supports.
(Source: https://help.prusa3d.com/article/support-material_1698)

### 2. Choose a Design for the Final Project

**Part Description and Purpose**

Our team chose to design a battery holder for our final project. The holder will securely position the batteries and provide a connection to supply power to the Arduino. It will also help protect the batteries and keep the wiring organized.

**Important Dimensions and Assumptions**

The design is intended for AA-sized 14500 batteries, which have a nominal diameter of 14 mm and length of 50 mm. We assume that additional clearance will be needed to fit the batteries and electrical contacts properly. The final dimensions will be checked during CAD modelling.

**Design Reference**

- **Reference title:** AA 14500 B
attery Holder
- **Creator:** @ffosl_3141800
- **Link:** [Original reference link to be added](https://www.printables.com/model/1327766-parametric-spring-contacts-battery-box-for-aa-cell/files)
- **License:** Free
- **Recommended material:** ABS 
- **Proposed material:** PETG, because of its toughness and better heat resistance compared with PLA.

**Proposed Print Orientation**

We plan to print the battery holder with its largest flat bottom surface facing the print bed. This should improve stability during printing and reduce the need for temporary supports inside the battery compartments.

**Proposed Adaptation**

We plan to adapt the battery holder by adding a dedicated opening for wires that connect the battery terminals to the Arduino. This will help organize the electrical connections and prevent the wires from being pinched.

### 3. Practise SolidWorks individually

- Tutorial source: https://youtu.be/RdXIB7IHMT4
- Representative native file: [Elevated-lab02-practice.stl](./Elevated-lab02-practice.stl)

**Practice Screenshot**
![Elevated: Practice Finished](./Practice.png)


Insert **one representative practice screenshot** and caption it with the team name and stage reached. For example, use `![Team name: practice stage](practice.png)` with your uploaded filename. Each member should describe their own practice operation in the contribution table below; separate individual submissions are not required.

### 4. Begin the Team Design

**Part Purpose and Measurable Requirement**

Our team is designing a battery holder to securely hold AA 14500 batteries and provide a power connection to an Arduino in our final project.

Our initial design target is a battery enclosure measuring **160 mm × 30 mm × 80 mm** (length × width × height), with an internal divider at a height of 40 mm. These dimensions are preliminary design assumptions and will be checked against the battery sizes, electrical contacts, and wiring requirements.

**Source of Dimensions and Assumptions**

- Battery dimensions: Standard 14500 battery size, approximately 14 mm in diameter and 50 mm in length.
- Enclosure dimensions: Proposed by our team based on the intended battery arrangement.
- Assumption: Additional clearance is required for battery contacts, wires, and the enclosure walls.

**Dimensioned Starting Sketch**
![Starting-sketch.jpg](./starting-sketch.jpg)

**Initial CAD Document and First Feature**

- Initial CAD file: [Elevated-design.stl](./Elevated-design.stl)

- First feature: We started by creating a rectangular sketch for the main enclosure and defining its overall dimensions. The next step was to extrude the sketch to form the initial 3D body.

**CAD Software and Remaining Work**

We plan to continue developing the model using **SolidWorks** after class. The remaining tasks include completing the battery compartments, adding mounting features and cable openings, checking dimensions, and exporting the model as an STL file for 3D printing.

**Unresolved Difficulties**

We still need to verify the clearances for the batteries and electrical contacts, ensure the internal compartments fit the intended arrangement, and check whether the final design can be printed without excessive supports.
### Design Completed After Class

- **CAD application/version:** SOLIDWORKS 2026.
- **Design approach:** We reconstructed the battery holder based on an existing reference CAD model rather than creating a completely new design from scratch.
- **Source credit:** The original battery holder CAD file was used as a reference for the overall shape, dimensions, and battery placement.
- **Scope of work:** We focused on recreating and adapting the battery holder geometry in SOLIDWORKS 2026 for use in our final project. The work was limited to the battery holder component rather than the entire project assembly.

| Dimension/check | Intended value and reason | CAD result and checking method |
| --- | --- | --- |
| Critical dimension | The battery holder must securely store the batteries and prevent unwanted movement. | Checked the battery compartment dimensions in SOLIDWORKS 2026 using the Smart Dimension tool to verify sufficient space for the batteries. |


**final-model image**: 
![final-model.png](./final-model.png)

- Explain what you created or changed, any revision and any remaining limitation.
- Link the final native CAD document and STL. State the export units or settings and whether you reopened the STL and checked its size.
- Propose one physical test that would check the part's fit or function.

## Contributions

Use one row per member and update it as work develops. Each member should contribute using their own GitHub account and explain their individual practice and team design work.

## Contributions

| GitHub username | Individual practice operation I can explain | Team design contribution and result I can explain |
|---|---|---|
| **ngmheightn** | Practised creating 2D sketches in SolidWorks, applying dimensions and geometric constraints, and using the Extruded Boss/Base feature to convert sketches into 3D objects. Followed the assigned tutorial to practise modelling and understand the basic SolidWorks workflow. | Coordinated the battery-holder design process and helped establish the main dimensions based on AA 14500 battery specifications. Contributed to planning the overall structure and checking whether the design could securely hold the batteries. |
| **hung0109ie-arch** | Practised creating sketches, using geometric relations, and applying Extruded Cut to remove material from solid models. Explored how different features can be combined to create more complex mechanical components. | Contributed to designing the battery compartments and positioning the batteries within the holder. Helped determine appropriate spacing and clearance to allow batteries to be inserted and removed while maintaining a secure fit. |
| **HuynhNgocDangKhoaCECS** | Practised using SolidWorks sketching tools, applying dimensions, and modifying 3D features. Explored how to edit sketches and update existing models without rebuilding the entire part. | Contributed to the mechanical details of the battery holder, including the proposed wire-routing opening for connecting the batteries to the Arduino. Helped consider how the design could protect electrical connections and prevent wires from being pinched. |
| **Quanmapne** | Practised building a 3D model from a 2D sketch, applying dimensions, and inspecting the model from different viewpoints. Reviewed the tutorial model to understand the relationship between sketches, features, and the final geometry. | Contributed to reviewing the battery-holder design for 3D printing feasibility, including component fit, accessibility, and potential printing difficulties. Helped prepare or review the model files and supporting documentation for the team's GitHub submission. |

### Team Design Summary

Our team worked collaboratively to develop a 3D-printable battery holder for AA 14500 batteries intended for use with an Arduino-based system. The design work focused on battery positioning, dimensional accuracy, secure mounting, wire management, and 3D-printing feasibility.

Each member practised SolidWorks modelling operations individually and contributed to a different aspect of the team design. The team documented its progress through CAD files, screenshots, and the GitHub repository.

## Sources and AI use
Generative AI were utilized in the lab session for decision-making, image generation of the prototype as well as material suggestion. All of these use were to fine-tune properties of our prototype model. 
List other sources. If AI was used, identify the tool, relevant prompt and output, and your verification or corrections. Otherwise, write “No AI used.”

Before submission, check the files and links against the [Lab 2 handout](https://vinuni-cecs1011.github.io/labs/lab-02.html#save-and-submit). Include your team name, ordinary repository link, report path and full SHA in the Canvas record. Copy the latest full repository commit SHA after saving everything; keep it out of this report.
