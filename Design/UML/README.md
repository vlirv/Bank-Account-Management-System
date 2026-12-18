# UML Diagrams

Source files (`.puml`) are written in [PlantUML](https://plantuml.com). The rendered images are in `images/`.

| # | Diagram | Image |
|---|---|---|
| 1 | Use Case Diagram | ![](images/use-case.png) |
| 2 | Class Diagram | ![](images/class-diagram.png) |
| 3 | Object Diagram (example linked lists) | ![](images/object-diagram.png) |
| 4 | Sequence – Deposit | ![](images/sequence-deposit.png) |
| 5 | Activity – Close Account (delete first / middle / last) | ![](images/activity-close-account.png) |

To re-render after editing a `.puml` file:

```bash
java -jar plantuml.jar -tpng -o images *.puml
```
