# UML Diagrams

Source files (`.puml`) are written in [PlantUML](https://plantuml.com). The rendered images are in `images/`.

| # | Diagram | Image |
|---|---|---|
| 1 | Use Case Diagram | ![](images/use-case.png) |
| 2 | Class Diagram | ![](images/class-diagram.png) |
| 3 | Object Diagram (example linked lists) | ![](images/object-diagram.png) |
| 4 | Sequence – Open Account | ![](images/sequence-open-account.png) |
| 5 | Sequence – Deposit | ![](images/sequence-deposit.png) |
| 6 | Sequence – Withdraw | ![](images/sequence-withdraw.png) |
| 7 | Sequence – Close Account | ![](images/sequence-close-account.png) |
| 8 | Sequence – Account Statement | ![](images/sequence-statement.png) |
| 9 | Activity – Main Menu | ![](images/activity-main-menu.png) |
| 10 | Activity – Withdraw | ![](images/activity-withdraw.png) |
| 11 | Activity – Close Account (delete first / middle / last) | ![](images/activity-close-account.png) |
| 12 | State – Bank Account | ![](images/state-account.png) |

To re-render after editing a `.puml` file:

```bash
java -jar plantuml.jar -tpng -o images *.puml
```
