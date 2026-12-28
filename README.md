# Sentinel-edge
Embedded intelligent system for industrial equipment monitoring and anomaly detection

## M1 — Matériel et câblage ESP32

Responsable : Ulrich.

Schéma du prototype de surveillance : ESP32, accéléromètre ADXL345,
capteur de température TMP36, mesure de courant INA219 et moteur DC
alimenté en 5 V, commandé par un driver TB6612FNG.

### Schéma de câblage

![Schéma de câblage ESP32, capteurs et moteur DC](hardware/m1/schema-m1.png)

[Fichier source Cirkit Designer](hardware/m1/sentinel-edge-m1.ckt)

### Affectation des broches

| Fonction | GPIO ESP32 |
|---|---|
| SDA — ADXL345 et INA219 | 21 |
| SCL — ADXL345 et INA219 | 22 |
| Interruption INT1 — ADXL345 | 23 |
| Sortie analogique — TMP36 | 34 |
| PWM moteur — PWMA | 33 |
| Direction moteur — AIN1 | 26 |
| Direction moteur — AIN2 | 25 |
| Activation du driver — STBY | 27 |
| LED d’alerte | 19 |
| Bouton de recalibrage | 18 |

### Alimentations et validation

- ESP32 alimenté séparément par USB.
- Capteurs et logique du driver alimentés en 3,3 V.
- Alimentation moteur : +5 V → interrupteur → INA219 VIN+ ;
  INA219 VIN− → VM du driver.
- Masse commune entre les alimentations et les composants.
- Résistance de 10 kΩ entre STBY et GND pour maintenir le driver
  en veille lorsque la commande n’est pas pilotée.

Statut : schéma du prototype examiné ; validation sur matériel à réaliser.
Le courant de blocage du moteur et la capacité des modules, des fils
et de la plaque à essai restent à confirmer avant les essais.
