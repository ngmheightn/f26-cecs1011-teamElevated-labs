# Lab 2 – SHAPE: Explore and Design

- Team name:
- Members' GitHub usernames:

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

### 2. Choose a design for the final project

- Describe where the part would be used in your final project and what it would support, protect or position. Identify one important dimension or connection and label assumptions.
- Give the reference title, creator, link, license and available file types. State the recommended material, or write “not stated,” and explain your proposed print orientation.
- Propose one simple adaptation for your project. If browsing is inaccessible, identify the supplied example or your own design route and its project use instead.

### 3. Practise SolidWorks individually

- Tutorial source:
- Stage reached:
- Representative native file: `TEAMNAME-lab02-practice.SLDPRT` (replace this with the actual link).

Insert **one representative practice screenshot** and caption it with the team name and stage reached. For example, use `![Team name: practice stage](practice.png)` with your uploaded filename. Each member should describe their own practice operation in the contribution table below; separate individual submissions are not required.

### 4. Begin the team design

- State your part's purpose and one measurable requirement, with a reason. Identify the source of its dimensions and label assumptions.
- Insert **one dimensioned starting sketch**, using a line such as `![Starting sketch](starting-sketch.png)` with your uploaded filename.
- Link the initial CAD document and describe the sketch or first feature created in class. If the same file is updated later, its earlier version remains in Git history.
- State which CAD software you will use after class and what remains to be completed. Record any unresolved access or modelling difficulty.

## Design completed after class

- CAD application/version:
- State whether you created a new model, adapted a reference or reconstructed a limited feature. Credit any reused source and identify the scope.

| Dimension/check | Intended value and reason | CAD result and checking method |
| --- | --- | --- |
| Critical dimension | | |
| Another relevant dimension | | |

Insert **one final-model image** showing the checked dimensions, using a line such as `![Final model and checked dimensions](final-model.png)`. Retain the starting sketch in the classroom record. There should be **three images in total**, including the practice screenshot.

- Explain what you created or changed, any revision and any remaining limitation.
- Link the final native CAD document and STL. State the export units or settings and whether you reopened the STL and checked its size.
- Propose one physical test that would check the part's fit or function.

## Contributions

Use one row per member and update it as work develops. Each member should contribute using their own GitHub account and explain their individual practice and team design work.

| GitHub username | Individual practice operation I can explain | Team design contribution and result I can explain |
| --- | --- | --- |
| | | |

## Sources and AI use

List other sources. If AI was used, identify the tool, relevant prompt and output, and your verification or corrections. Otherwise, write “No AI used.”

Before submission, check the files and links against the [Lab 2 handout](https://vinuni-cecs1011.github.io/labs/lab-02.html#save-and-submit). Include your team name, ordinary repository link, report path and full SHA in the Canvas record. Copy the latest full repository commit SHA after saving everything; keep it out of this report.
